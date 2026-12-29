# The kit: every tool and library this port needs, in one image, without a single game file. build-with-docker.sh and
# build-with-docker.bat (repository root) make it and run it on your own disc and title update.
FROM docker.io/devkitpro/devkita64:20260219 AS devkit
RUN git clone -q -b devkit-20261117 https://github.com/ouncebrew/ounce-devkit /tmp/ounce-devkit \
 && sh /tmp/ounce-devkit/install.sh && rm -rf /tmp/ounce-devkit

FROM docker.io/library/ubuntu:24.04 AS libs
ENV DEBIAN_FRONTEND=noninteractive DEVKITPRO=/opt/devkitpro PATH=/root/.cargo/bin:/root/.local/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates curl file git cmake ninja-build \
    build-essential clang-20 libclang-20-dev python3 python3-venv pipx python3-mako python3-yaml python3-packaging \
    flex bison pkg-config zstd libzstd-dev zlib1g-dev libexpat1-dev libdrm-dev spirv-tools \
 && pipx install 'meson>=1.7' && pipx inject meson mako pyyaml packaging \
 && curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y --profile minimal
COPY --from=devkit /opt/devkitpro /opt/devkitpro
COPY switch2/drako /port/switch2/drako
COPY switch2/tools/build-libs.sh /port/switch2/tools/build-libs.sh
RUN LIBCLANG_PATH=/usr/lib/llvm-20/lib /port/switch2/tools/build-libs.sh /libs \
 && mkdir -p /kit/murasama/out/shaderkit-switch2 && cp -a /libs/drako-prefix /kit/ \
 && cp -a /libs/murasama/out/shaderkit-switch2/prefix /kit/murasama/out/shaderkit-switch2/

FROM docker.io/library/ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive DEVKITPRO=/opt/devkitpro
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates git cmake ninja-build build-essential \
    clang-20 python3 && rm -rf /var/lib/apt/lists/*
COPY --from=devkit /opt/devkitpro /opt/devkitpro
COPY --from=libs /kit /libs
COPY . /port
ENTRYPOINT ["/port/switch2/docker/run.sh"]
