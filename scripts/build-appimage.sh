#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
TOOLS_DIR="$BUILD_DIR/tools"
APPDIR="$BUILD_DIR/AppDir"

LINUXDEPLOY_URL="https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage"
QT_PLUGIN_URL="https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/continuous/linuxdeploy-plugin-qt-x86_64.AppImage"

echo "==> Building native C11 + Qt6 binaries..."
make -C "$ROOT_DIR" -j"$(nproc)" all

echo "==> Preparing AppDir at $APPDIR..."
rm -rf "$APPDIR"
mkdir -p "$APPDIR/usr/bin" \
         "$APPDIR/usr/share/dualsense-controller" \
         "$APPDIR/usr/share/applications" \
         "$APPDIR/usr/share/icons/hicolor/scalable/apps"

cp "$BUILD_DIR/dualsense-controller" "$APPDIR/usr/bin/dualsense-controller"
cp "$BUILD_DIR/dualsense-ctl" "$APPDIR/usr/bin/dualsense-ctl"
cp "$ROOT_DIR/udev/70-dualsense.rules" "$APPDIR/usr/share/dualsense-controller/70-dualsense.rules"
cp "$ROOT_DIR/packaging/dualsense-controller.desktop" "$APPDIR/usr/share/applications/dualsense-controller.desktop"
cp "$ROOT_DIR/packaging/dualsense-controller.svg" "$APPDIR/usr/share/icons/hicolor/scalable/apps/dualsense-controller.svg"

mkdir -p "$TOOLS_DIR"
LINUXDEPLOY="$TOOLS_DIR/linuxdeploy-x86_64.AppImage"
QT_PLUGIN="$TOOLS_DIR/linuxdeploy-plugin-qt-x86_64.AppImage"

if [ ! -f "$LINUXDEPLOY" ]; then
    echo "==> Downloading linuxdeploy..."
    curl -fL "$LINUXDEPLOY_URL" -o "$LINUXDEPLOY"
    chmod +x "$LINUXDEPLOY"
fi

if [ ! -f "$QT_PLUGIN" ]; then
    echo "==> Downloading linuxdeploy-plugin-qt..."
    curl -fL "$QT_PLUGIN_URL" -o "$QT_PLUGIN"
    chmod +x "$QT_PLUGIN"
fi

export PATH="$TOOLS_DIR:$PATH"
export QMAKE="${QMAKE:-/usr/bin/qmake6}"
export QML_SOURCES_PATHS="$ROOT_DIR/qml"
export EXTRA_QT_PLUGINS="platforms/libqwayland.so;platforms/libqoffscreen.so;waylanddecorationclient;wayland-shell-integration;xcbglintegrations"
export LDAI_OUTPUT="$BUILD_DIR/DualSense-Controller-x86_64.AppImage"
export NO_STRIP=1

echo "==> Step 1: Deploying base AppDir..."
cd "$BUILD_DIR"
"$LINUXDEPLOY" --appimage-extract-and-run \
    --appdir "$APPDIR" \
    --desktop-file "$APPDIR/usr/share/applications/dualsense-controller.desktop" \
    --icon-file "$APPDIR/usr/share/icons/hicolor/scalable/apps/dualsense-controller.svg"

echo "==> Step 2: Deploying Qt 6 & QML dependencies..."
"$QT_PLUGIN" --appimage-extract-and-run \
    --appdir "$APPDIR" \
    --exclude-library="kimg_*" \
    --exclude-library="libheif*" \
    --exclude-library="libjxl*" \
    --exclude-library="libopenjph*"

for relplat in \
    "platforms/libqwayland.so" \
    "platforms/libqoffscreen.so" \
    "wayland-shell-integration/libxdg-shell.so" \
    "wayland-graphics-integration-client/libqt-plugin-wayland-egl.so" \
    "wayland-decoration-client/libbradient.so"
do
    src="/usr/lib/qt6/plugins/$relplat"
    dst="$APPDIR/usr/plugins/$relplat"
    if [ -f "$src" ] && [ ! -f "$dst" ]; then
        mkdir -p "$(dirname "$dst")"
        cp "$src" "$dst"
        "$LINUXDEPLOY" --appimage-extract-and-run --appdir "$APPDIR" --deploy-deps-only="$dst"
    fi
done

echo "==> Step 3: Generating AppImage..."
"$LINUXDEPLOY" --appimage-extract-and-run \
    --appdir "$APPDIR" \
    --output appimage

echo "==> Built: $LDAI_OUTPUT"
ls -lh "$LDAI_OUTPUT"
