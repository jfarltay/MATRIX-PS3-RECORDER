#!/usr/bin/env bash
set -Eeuo pipefail

: "${PS3DEV:?PS3DEV must point to the PS3DEV installation}"
: "${PSL1GHT:=$PS3DEV}"

required=(
  "$PS3DEV/ppu/bin/ppu-gcc"
  "$PS3DEV/ppu/bin/ppu-g++"
  "$PS3DEV/spu/bin/spu-gcc"
  "$PS3DEV/bin/sprxlinker"
  "$PS3DEV/bin/fself"
  "$PS3DEV/bin/make_self"
  "$PS3DEV/bin/make_self_npdrm"
  "$PS3DEV/bin/package_finalize"
  "$PS3DEV/bin/sfo"
  "$PS3DEV/bin/pkg"
  "$PSL1GHT/ppu_rules"
  "$PSL1GHT/base_rules"
)

missing=0
for tool in "${required[@]}"; do
  if [[ -x "$tool" || -f "$tool" ]]; then
    printf 'OK      %s\n' "$tool"
  else
    printf 'MISSING %s\n' "$tool" >&2
    missing=1
  fi
done

if (( missing )); then
  echo "PS3 toolchain verification failed." >&2
  exit 1
fi

"$PS3DEV/ppu/bin/ppu-gcc" --version | head -n 1
echo "PS3DEV/PSL1GHT toolchain verification passed."
