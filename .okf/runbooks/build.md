---
type: Runbook
title: Build, install, test
description: Release and probe builds on macOS and Linux, and the test runs that gate a commit.
resource: install-macos.sh
tags: [freetype, build]
status: draft
generated: { by: Codex, at: 2026-12-21T00:49:00Z }
sources:
  - id: mac
    resource: install-macos.sh
    title: macOS installer
---

# Overview

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, installs, ad-hoc signs and enables `30-freetype.ini`. It fails on any warning from `src/` (`-Wall -Wextra`).[^mac]

Linux (Debian trixie, Ubuntu 24.04, whose FreeType 2.13.2 is the floor): `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files.

Probe build: `FREETYPE_CONFIGURE=--enable-freetype-probes bash install-macos.sh /opt/homebrew/opt/php@8.4/bin/php`. Run `tests/Probes` with a parent PHP that loads only this extension (`php -n -d extension=<extension_dir>/freetype.so -d memory_limit=128M vendor/bin/pest tests/Probes`): with every Homebrew extension loaded in the parent, a child's SIGSEGV does not end it and the run hangs. Then reinstall the release build. Never ship a probe build.

Version tags dispatch the APT and Homebrew builds for PHP 8.4 through 8.6, NTS and ZTS. APT uses `libfreetype-dev` to build and `fonts-dejavu-core` for tests. The Debian package builder and the Homebrew tap derive the runtime dependency on FreeType from the linked module.

Pest v5 uses ext-posi for optional memory reads. CI builds posi separately. A clean package test without posi skips two memory tests in addition to the probe tests.

Tests: `composer install`, then `XDEBUG_MODE=off php84 -d memory_limit=128M vendor/bin/pest` and the same with `zhp`. Gate a commit on the exit code.

[^mac]: macOS installer
