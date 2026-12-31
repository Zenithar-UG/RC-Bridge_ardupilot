#!/bin/bash
# Builds ArduRover (SITL) for the browser from this source tree. Needs Docker, nothing else.
# Result: rc-bridge/out/ardurover.js, rc-bridge/out/ardurover.wasm
set -euo pipefail
cd "$(dirname "$0")/.."
if ! command -v emcc >/dev/null; then
  exec docker run --rm -v "$PWD:/src" -e OWNER="$(id -u):$(id -g)" "emscripten/emsdk@sha256:b65cf3fb6a6737d45401458342164e1e5a1f20b5917bc4dc6c445bae6a0f10c1" bash /src/rc-bridge/build.sh
fi
export HOME=${BUILD_HOME:-/tmp/home} PYTHONPATH=${BUILD_PYLIB:-/tmp/pylib}
mkdir -p "$HOME"
git config --global --get-all safe.directory | grep -qx '\*' || git config --global --add safe.directory '*'
[ -d "$PYTHONPATH/dronecan" ] || pip install -q --target "$PYTHONPATH" empy==3.3.4 dronecan==1.0.27 pexpect==4.9.0 future==1.0.0 lxml==6.2.1 setuptools==84.2.1
./waf configure --board wasm --no-submodule-update
./waf rover -j"${JOBS:-$(nproc)}"
mkdir -p rc-bridge/out
cp build/wasm/bin/ardurover.js build/wasm/bin/ardurover.wasm rc-bridge/out/
[ -z "${OWNER:-}" ] || chown -R "$OWNER" build rc-bridge/out
