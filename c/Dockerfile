# Toolchain for the C implementations: gcc, make and clang-format.
# Used by the "c" service in compose.yaml; the source is mounted, not copied.

# Stage 1: fetch the clang-format binary from its PyPI wheel. pip picks the
# wheel for the target architecture (amd64/arm64); only the binary is kept,
# so the final image needs no Python. The version comes from
# tool-versions.env, shared with CI.
FROM python:3.13-slim-trixie AS clang-format
COPY tool-versions.env /tmp/tool-versions.env
RUN . /tmp/tool-versions.env \
	&& pip install --no-cache-dir --target /opt/clang-format \
		"clang-format==${CLANG_FORMAT_VERSION}"

# Stage 2: the toolchain image.
FROM debian:trixie-slim

RUN apt-get update \
	&& apt-get install -y --no-install-recommends gcc libc6-dev make \
	&& rm -rf /var/lib/apt/lists/*

COPY --from=clang-format \
	/opt/clang-format/clang_format/data/bin/clang-format \
	/usr/local/bin/clang-format

# A named user matching the host's UID/GID (passed from compose.yaml), so
# files written to the mounted c/ are owned by you, and the shell prompt
# shows a name instead of "I have no name!". Reuses the group if the GID
# already exists in the image (e.g. GID 20 on macOS).
ARG UID=1000
ARG GID=1000
RUN getent group "${GID}" >/dev/null || groupadd -g "${GID}" dev \
	&& useradd -m -u "${UID}" -g "${GID}" -s /bin/bash dev
USER dev

WORKDIR /work/c
CMD ["bash"]
