<?php

declare(strict_types=1);

if (! extension_loaded('fontconfig')) {
    throw new RuntimeException('The fontconfig extension is not loaded; run ./install-macos.sh or ./install-debian-trixie.sh');
}

/** Signal numbers a child process dies by (SIGBUS is 10 on macOS, 7 on Linux). */
const PROBE_SIGABRT = 6;
const PROBE_SIGBUS = PHP_OS_FAMILY === 'Darwin' ? 10 : 7;
const PROBE_SIGSEGV = 11;

/**
 * Skips a tests/Probes test unless the loaded ext-fontconfig is a probe build (--enable-fontconfig-probes),
 * the only build where env PHPFC_PROBE_OFF turns a kept refusal off.
 */
function requireProbeBuild(): void
{
    if (! defined('PHPFC_PROBES')) {
        test()->markTestSkipped('ext-fontconfig is not a probe build (configure --enable-fontconfig-probes): PHPFC_PROBES is undefined');
    }
}

/**
 * Runs $code in a child of this PHP, with the same ini configuration. The code is a function body: what it
 * returns comes back as 'result' (JSON), a throw as 'threw' ("Class: message"). $siteOff names the kept site
 * env PHPFC_PROBE_OFF turns off (a probe build only); null keeps every site.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function fcChild(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    try {
        \$result = (static function () {
    {$code}
        })();
        echo "\\nRESULT ", json_encode(\$result, JSON_PRESERVE_ZERO_FRACTION | JSON_PARTIAL_OUTPUT_ON_ERROR), "\\n";
    } catch (Throwable \$t) {
        echo "\\nREFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $base = tempnam(sys_get_temp_dir(), 'fc-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPFC_PROBE_OFF']);
    $env['XDEBUG_MODE'] = 'off';
    if ($siteOff !== null) {
        $env['PHPFC_PROBE_OFF'] = $siteOff;
    }

    // No -n: the child reads the same ini files and PHP_INI_SCAN_DIR as this PHP, so it loads the same module.
    $process = proc_open([PHP_BINARY, '-d', 'memory_limit=128M', $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    do {
        $status = proc_get_status($process);
    } while ($status['running'] && usleep(10_000) === null);
    proc_close($process);
    @unlink($base);
    @unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'exit' => $status['signaled'] ? null : $status['exitcode'],
        'result' => preg_match('/^RESULT (.*)$/m', $stdout, $m) === 1 ? json_decode($m[1], true) : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stdout' => $stdout,
        'stderr' => $stderr,
    ];
}

/**
 * Writes a TrueType font of one glyph, a triangle for 'A', with no name table, to $path; fontconfig names
 * its family after the file. The file is removed at shutdown.
 */
function outlineFont(string $path): string
{
    $glyph = pack('n5', 1, 0, 0, 500, 500).pack('n2', 2, 0)."\x01\x01\x01".pack('n3', 0, 500, -250 & 0xFFFF).pack('n3', 0, 0, 500)."\0";
    $tables = [
        'head' => pack('N4n2', 0x00010000, 0, 0, 0x5F0F3CF5, 0, 1000).str_repeat("\0", 16).pack('n9', 0, 0, 500, 500, 0, 8, 2, 1, 0),
        'hhea' => pack('Nn3', 0x00010000, 800, -200 & 0xFFFF, 0).str_repeat("\0", 24).pack('n', 2),
        'maxp' => pack('Nn', 0x00005000, 2),
        'hmtx' => pack('n4', 500, 0, 600, 0),
        'cmap' => pack('n4N', 0, 1, 3, 10, 12).pack('n2N6', 12, 0, 28, 0, 1, 0x41, 0x41, 1),
        'loca' => pack('N3', 0, 0, strlen($glyph)),
        'glyf' => $glyph,
    ];
    $directory = $body = '';
    $at = 12 + 16 * count($tables);
    foreach ($tables as $tag => $table) {
        $directory .= $tag.pack('N3', 0, $at + strlen($body), strlen($table));
        $body .= $table.str_repeat("\0", (4 - strlen($table) % 4) % 4);
    }
    file_put_contents($path, pack('Nn4', 0x00010000, count($tables), 0, 0, 0).$directory.$body);
    register_shutdown_function(static fn () => @unlink($path));

    return $path;
}

/** A pattern that matches the one file $path: FC_FILE is the first thing fontconfig matches on. */
function fileMatch(FcConfig $config, string $path): ?FcPattern
{
    $pattern = FcNameParse(':file='.addcslashes($path, '\\-:,=')) ?? throw new RuntimeException("FcNameParse failed for {$path}");
    FcConfigSubstitute($config, $pattern, FcMatchPattern);
    FcDefaultSubstitute($pattern);
    $match = FcFontMatch($config, $pattern, $result);
    FcPatternDestroy($pattern);

    return $match;
}

/**
 * The current configuration and a substituted pattern for $name, ready for FcFontMatch or FcFontSort.
 *
 * @return array{0: FcConfig, 1: FcPattern}
 */
function substituted(string $name): array
{
    $config = FcInitLoadConfigAndFonts() ?? throw new RuntimeException('FcInitLoadConfigAndFonts failed');
    $pattern = FcNameParse($name) ?? throw new RuntimeException("FcNameParse failed for {$name}");
    FcConfigSubstitute($config, $pattern, FcMatchPattern);
    FcDefaultSubstitute($pattern);

    return [$config, $pattern];
}

/**
 * Every string left in $list, which is then done (FcStrListDone).
 *
 * @return list<string>
 */
function drained(?FcStrList $list): array
{
    $out = [];
    while ($list !== null && ($s = FcStrListNext($list)) !== null) {
        $out[] = $s;
    }
    if ($list !== null) {
        FcStrListDone($list);
    }

    return $out;
}
