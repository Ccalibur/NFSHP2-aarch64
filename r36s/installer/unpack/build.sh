#!/bin/sh
# Builds nfshp2-unpack in Docker: r36s/build/armhf/nfshp2-unpack, one static
# 32-bit ARM program (musl), so it runs wherever the port does and needs
# no libraries from the firmware. r36s/package.sh puts it in nfshp2/tools/.
#
#   r36s/installer/unpack/build.sh
set -eu
here=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd))
r36s=$(cd "$(dirname "$0")/../.." && (pwd -W 2>/dev/null || pwd))
ARCH=${ARCH:-armhf}
if [ "$ARCH" = aarch64 ]; then
    target=aarch64-unknown-linux-musl
    cpu=cortex-a53
else
    target=armv7-unknown-linux-musleabihf
    cpu=cortex-a7
fi
MSYS_NO_PATHCONV=1 docker run --rm -v "$here:/src:ro" -v "$r36s/build:/out" \
    "${IMAGE:-rust:1.88-bookworm}" sh -ec "
        rustup target add $target >/dev/null
        CARGO_TARGET_DIR=/tmp/t RUSTFLAGS='-C linker=rust-lld -C target-cpu=$cpu' \
            cargo build --quiet --release --locked --manifest-path /src/Cargo.toml --target $target
        mkdir -p /out/$ARCH
        cp /tmp/t/$target/release/nfshp2-unpack /out/$ARCH/nfshp2-unpack"
echo "r36s/build/$ARCH/nfshp2-unpack"
