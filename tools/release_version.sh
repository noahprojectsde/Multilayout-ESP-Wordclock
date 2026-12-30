#!/bin/sh
# Decides whether a push to main publishes a release. Prints release=true/false
# for the version in FIRMWARE_VERSION; existing tags are read from stdin.
# A release needs a version vX.Y.Z-wcN that is newer than every such tag, so
# upstream version numbers and old values never publish anything.
set -e
pattern='^v[0-9]+\.[0-9]+\.[0-9]+-wc[0-9]+$'
version=$(tr -d '[:space:]' < "${1:-FIRMWARE_VERSION}")
echo "$version" | grep -Eq "$pattern" || { echo "FIRMWARE_VERSION '$version' is not vX.Y.Z-wcN" >&2; exit 1; }
tags=$(grep -E "$pattern" || true)
newest=$(printf '%s\n%s\n' "$tags" "$version" | sort -V | tail -n 1)
echo "version=$version"
if [ "$newest" = "$version" ] && ! echo "$tags" | grep -qxF "$version"; then
	echo "release=true"
else
	echo "release=false"
fi
