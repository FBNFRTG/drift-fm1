#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
for mode in host audio audio48 name device loader; do
 flags=''
 case "$mode" in
 audio) flags='-DTEST_UAC=1';;
 audio48) flags='-DTEST_UAC=1 -DTEST_48K=1';;
 name) flags='-DFELUCCA_USB_HOST_NAME=1';;
 device) flags='-DTEST_HOST=0';;
 loader) flags='-DFELUCCA_LOADER=1';;
 esac
 cc -O1 -g -fsanitize=address,undefined -Ibuild/gen $flags -o "build/usb-$mode-test" tests/usb_host_test.c
 ASAN_OPTIONS=detect_leaks=0 "build/usb-$mode-test"
done
