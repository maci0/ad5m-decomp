#!/bin/sh
# /bin/create-rsa.sh: Generate a per-device RSA keypair (key.priv / key.pub).
# Usage: create-rsa.sh [output_dir]   (defaults to /opt)

set -e

OUT_DIR="${1:-/opt}"
OPENSSL_BIN="$(command -v openssl || true)"
if [ -z "$OPENSSL_BIN" ] && [ -x /opt/openssl-1.0.2d/bin/openssl ]; then
    OPENSSL_BIN="/opt/openssl-1.0.2d/bin/openssl"
fi

if [ -z "$OPENSSL_BIN" ]; then
    echo "create-rsa.sh: openssl binary not found" >&2
    exit 1
fi

mkdir -p "$OUT_DIR"
PRIV_KEY="${OUT_DIR%/}/key.priv"
PUB_KEY="${OUT_DIR%/}/key.pub"

umask 077
"$OPENSSL_BIN" genrsa -out "$PRIV_KEY" 2048
chmod 0600 "$PRIV_KEY"
"$OPENSSL_BIN" rsa -in "$PRIV_KEY" -pubout -out "$PUB_KEY"
chmod 0644 "$PUB_KEY"
