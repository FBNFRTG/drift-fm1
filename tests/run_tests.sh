#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
cc -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -ffp-contract=off -w -Ibuild/gen -Ifirmware/src '-DFELUCCA_VERSION="DRIFT 1.1.1"' -o build/drift-backup-firmware-test tests/drift_backup_firmware_test.c -lm
build/drift-backup-firmware-test
node web/backup/test.mjs
node tests/backup_native_test.mjs
node web/samples/test.mjs
node web/install/test.mjs
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift-test tests/drift_test.c -lm
build/drift-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/delay-bar-test tests/delay_bar_test.c -lm
build/delay-bar-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift092-test tests/drift092_test.c -lm
build/drift092-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift093-test tests/drift093_test.c -lm
build/drift093-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift094-test tests/drift094_test.c -lm
build/drift094-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift095-test tests/drift095_test.c -lm
build/drift095-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift09-test tests/drift09_test.c -lm
build/drift09-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift096-test tests/drift096_test.c -lm
build/drift096-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift100-test tests/drift100_test.c -lm
build/drift100-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift101-ui-test tests/drift101_test.c -lm
build/drift101-ui-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift110-test tests/drift110_test.c -lm
build/drift110-test
cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/drift111-test tests/drift111_test.c -lm
build/drift111-test
cc -O2 -o build/ota-test tests/ota_test.c
build/ota-test build/felucca.fwsc
cc -O2 -o build/ldr-test tests/ldr_test.c
build/ldr-test build/felucca.fwsc build/felucca.fwsc
if [ -f build/emu/felucca.wasm ]; then node web/emu/drift_test.mjs; fi
