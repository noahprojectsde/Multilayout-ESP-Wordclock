#!/bin/sh
# Dry run of the release decision, no release is created.
cd "$(dirname "$0")/.." || exit 1
f=$(mktemp); trap 'rm -f "$f"' EXIT
tags='V5.0.0
v5.0.0-wc7
v5.0.0-wc9
v5.0.0-wc8-test1
V5.1.1'
check() { # version expected
	echo "$1" > "$f"
	got=$(echo "$tags" | sh tools/release_version.sh "$f" 2>/dev/null | sed -n 's/^release=//p')
	[ "${got:-error}" = "$2" ] || { echo "FAIL $1: expected $2, got ${got:-error}"; exit 1; }
}
check v5.0.0-wc10 true
check v5.1.0-wc1 true
check v5.0.0-wc9 false
check v5.0.0-wc7 false
check v5.0.0-wc8 false
check V5.1.2 error
check v5.0.0-wc10-test1 error
echo "release decision ok"
