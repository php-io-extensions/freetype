<?php

declare(strict_types=1);

if (! extension_loaded('freetype')) {
    throw new RuntimeException('The freetype extension is not loaded; run ./install-macos.sh or ./install-debian-trixie.sh');
}

/** The monospace test font: Menlo (face 0 of the collection) on macOS, DejaVu Sans Mono on Linux. */
function monoFont(): string
{
    return PHP_OS_FAMILY === 'Darwin'
        ? '/System/Library/Fonts/Menlo.ttc'
        : '/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf';
}

/**
 * Writes a variable font the tests know every value of, and answers its path. 1000 units an em; four
 * axes in this order: 'wght' 100..400..900, 'wdth' 50..100..200, 'opsz' 8..12..144, 'slnt' -10..0..0.
 * Glyph 1 ('A') is a triangle (0,0) (500,0) (250,500), 600 wide at the default; 'HVAR' makes it 200
 * wider at the 'wght' maximum and 100 narrower at its minimum, and 'gvar' moves its top point 100 up
 * at the 'wght' maximum. Two named instances: name ID 300 at wght 700, wdth 150, opsz 12, slnt -10, and
 * name ID 301 at wght 200 and the other defaults. The file is removed at shutdown.
 */
function variableFont(): string
{
    $f2dot14 = static fn (float $v): string => pack('n', ((int) round($v * 16384)) & 0xFFFF);
    $fixed = static fn (float $v): string => pack('N', ((int) round($v * 65536)) & 0xFFFFFFFF);
    $axes = [['wght', 100, 400, 900], ['wdth', 50, 100, 200], ['opsz', 8, 12, 144], ['slnt', -10, 0, 0]];
    $instances = [300 => [700, 150, 12, -10], 301 => [200, 100, 12, 0]];
    $fvar = pack('n8', 1, 0, 16, 2, count($axes), 20, count($instances), 4 * count($axes) + 4);
    foreach ($axes as $i => [$tag, $minimum, $default, $maximum]) {
        $fvar .= $tag.$fixed($minimum).$fixed($default).$fixed($maximum).pack('n2', 0, 256 + $i);
    }
    foreach ($instances as $name => $coordinates) {
        $fvar .= pack('n2', $name, 0).implode('', array_map($fixed, $coordinates));
    }
    // HVAR: two regions on 'wght' (its maximum, its minimum); the other axes take no part
    $regions = [[1.0, 200], [-1.0, -100]];
    $list = pack('n2', count($axes), count($regions));
    $deltas = '';
    foreach ($regions as [$peak, $delta]) {
        $list .= $f2dot14(min(0.0, $peak)).$f2dot14($peak).$f2dot14(max(0.0, $peak)).str_repeat($f2dot14(0.0), 3 * (count($axes) - 1));
        $deltas .= pack('n', $delta & 0xFFFF);
    }
    $data = pack('n3', 2, count($regions), count($regions)).pack('n*', ...array_keys($regions)).str_repeat("\0", 2 * count($regions)).$deltas;
    // gvar: glyph 1, one tuple peaking at the 'wght' maximum, every point (3 and 4 phantom): the top point 100 up
    $tuple = "\0".chr(0x80 | 6).chr(0x80 | 1).chr(0x40).pack('n', 100).chr(0x80 | 3);   // all points; x: 7 zeros; y: 2 zeros, +100, 4 zeros
    $glyphData = pack('n2', 1, 4 + 4 + 2 * count($axes)).pack('n2', strlen($tuple), 0x8000 | 0x2000).$f2dot14(1.0).str_repeat($f2dot14(0.0), count($axes) - 1).$tuple;
    $gvarHeader = 20 + 4 * 3;
    $glyph = pack('n5', 1, 0, 0, 500, 500).pack('n2', 2, 0)."\x01\x01\x01".pack('n3', 0, 500, -250 & 0xFFFF).pack('n3', 0, 0, 500)."\0";
    $tables = [
        'head' => pack('N4n2', 0x00010000, 0, 0, 0x5F0F3CF5, 0, 1000).str_repeat("\0", 16).pack('n9', 0, 0, 500, 500, 0, 8, 2, 1, 0),
        'hhea' => pack('Nn3', 0x00010000, 800, -200 & 0xFFFF, 0).str_repeat("\0", 24).pack('n', 2),
        'maxp' => pack('Nn', 0x00005000, 2),
        'hmtx' => pack('n4', 500, 0, 600, 0),
        'cmap' => pack('n4N', 0, 1, 3, 10, 12).pack('n2N6', 12, 0, 28, 0, 1, 0x41, 0x41, 1),
        'loca' => pack('N3', 0, 0, strlen($glyph)),
        'glyf' => $glyph,
        'fvar' => $fvar,
        'HVAR' => pack('n2N4', 1, 0, 20, 0, 0, 0).pack('nNnN', 1, 12, 1, 12 + strlen($list)).$list.$data,
        'gvar' => pack('n4Nn2N', 1, 0, count($axes), 0, $gvarHeader, 2, 1, $gvarHeader).pack('N3', 0, 0, strlen($glyphData)).$glyphData,
    ];
    $directory = $body = '';
    $at = 12 + 16 * count($tables);
    foreach ($tables as $tag => $table) {
        $directory .= $tag.pack('N3', 0, $at + strlen($body), strlen($table));
        $body .= $table.str_repeat("\0", (4 - strlen($table) % 4) % 4);
    }
    $path = tempnam(sys_get_temp_dir(), 'ft-variable').'.ttf';
    file_put_contents($path, pack('Nn4', 0x00010000, count($tables), 0, 0, 0).$directory.$body);
    register_shutdown_function(static function () use ($path): void {
        @unlink($path);
        @unlink(substr($path, 0, -4));
    });

    return $path;
}

/**
 * Writes a font of bitmaps only and answers its path: 1000 units an em, glyph 1 ('A') in one strike of 8 pixels to
 * the em, 1 bit a pixel, 8 by 8 with every pixel on, 8 above the baseline and 8 wide. No glyph has an outline. The
 * file is removed at shutdown.
 */
function strikeFont(): string
{
    $line = pack('c10x2', 8, 0, 8, 1, 0, 0, 0, 0, 8, 0);
    $size = pack('N4', 56, 24, 1, 0).$line.$line.pack('n2C3c', 1, 1, 8, 8, 1, 1);
    $tables = [
        'head' => pack('N4n2', 0x00010000, 0, 0, 0x5F0F3CF5, 0, 1000).str_repeat("\0", 16).pack('n9', 0, 0, 1000, 1000, 0, 8, 2, 1, 0),
        'hhea' => pack('Nn3', 0x00010000, 800, -200 & 0xFFFF, 0).str_repeat("\0", 24).pack('n', 2),
        'maxp' => pack('Nn', 0x00005000, 2),
        'hmtx' => pack('n4', 1000, 0, 1000, 0),
        'cmap' => pack('n4N', 0, 1, 3, 10, 12).pack('n2N6', 12, 0, 28, 0, 1, 0x41, 0x41, 1),
        // EBLC: one size; its array of one subtable for glyph 1; that subtable, format 1, images in EBDT from byte 4
        'EBLC' => pack('N2', 0x00020000, 1).$size.pack('n2N', 1, 1, 8).pack('n2N3', 1, 1, 4, 0, 13),
        // EBDT: glyph 1 in image format 1, small metrics (8 high, 8 wide, bearing 0 and 8, advance 8), a byte a row
        'EBDT' => pack('N', 0x00020000).pack('C2c2C', 8, 8, 0, 8, 8).str_repeat("\xff", 8),
    ];
    $directory = $body = '';
    $at = 12 + 16 * count($tables);
    foreach ($tables as $tag => $table) {
        $directory .= $tag.pack('N3', 0, $at + strlen($body), strlen($table));
        $body .= $table.str_repeat("\0", (4 - strlen($table) % 4) % 4);
    }
    $path = tempnam(sys_get_temp_dir(), 'ft-strike').'.ttf';
    file_put_contents($path, pack('Nn4', 0x00010000, count($tables), 0, 0, 0).$directory.$body);
    register_shutdown_function(static function () use ($path): void {
        @unlink($path);
        @unlink(substr($path, 0, -4));
    });

    return $path;
}

/** The $count bytes at $address: copied into memory ext-posi holds, read there, and that memory freed. */
function bytesAt(int $address, int $count): string
{
    $copy = posi_mem_alloc($count);
    memcpy($copy, $address, $count);
    $bytes = posi_mem_read($copy, $count);
    posi_mem_free($copy);

    return $bytes;
}

function monoFamily(): string
{
    return PHP_OS_FAMILY === 'Darwin' ? 'Menlo' : 'DejaVu Sans Mono';
}

/** Signal numbers a child process dies by (SIGBUS is 10 on macOS, 7 on Linux). */
const PROBE_SIGBUS = PHP_OS_FAMILY === 'Darwin' ? 10 : 7;
const PROBE_SIGSEGV = 11;

/**
 * Skips a tests/Probes test unless the loaded ext-freetype is a probe build (--enable-freetype-probes),
 * the only build where env PHPFT_PROBE_OFF turns a kept refusal off.
 */
function requireProbeBuild(): void
{
    if (! defined('PHPFT_PROBES')) {
        test()->markTestSkipped('ext-freetype is not a probe build (configure --enable-freetype-probes): PHPFT_PROBES is undefined');
    }
}

/**
 * Runs $code in a child of this PHP, with the same ini configuration. The code is a function body: what it
 * returns comes back as 'result' (JSON), a throw as 'threw' ("Class: message"). $siteOff names the kept
 * site env PHPFT_PROBE_OFF turns off (a probe build only); null keeps every site. $gmalloc runs the child
 * under libgmalloc with Zend's allocator off, so a native read of freed or short PHP memory faults.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function ftChild(string $code, ?string $siteOff = null, bool $gmalloc = false): array
{
    if ($gmalloc && PHP_OS_FAMILY !== 'Darwin') {
        test()->markTestSkipped('the probe faults its over-read at a libgmalloc guard page, which only macOS has');
    }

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

    $base = tempnam(sys_get_temp_dir(), 'ft-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPFT_PROBE_OFF'], $env['DYLD_INSERT_LIBRARIES'], $env['USE_ZEND_ALLOC']);
    $env['XDEBUG_MODE'] = 'off';
    if ($siteOff !== null) {
        $env['PHPFT_PROBE_OFF'] = $siteOff;
    }
    if ($gmalloc) {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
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
 * A library and the mono test face on it.
 *
 * @return array{0: FT_Library, 1: FT_Face}
 */
function monoFace(): array
{
    FT_Init_FreeType($lib) === 0 || throw new RuntimeException('FT_Init_FreeType failed');
    FT_New_Face($lib, monoFont(), 0, $face) === 0 || throw new RuntimeException('FT_New_Face failed for '.monoFont());

    return [$lib, $face];
}
