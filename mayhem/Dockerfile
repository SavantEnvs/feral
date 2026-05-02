FROM --platform=linux/amd64 ubuntu:22.04 AS builder

RUN apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y ca-certificates gpg wget && \
    wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc 2>/dev/null | \
        gpg --dearmor - > /usr/share/keyrings/kitware-archive-keyring.gpg && \
    echo "deb [signed-by=/usr/share/keyrings/kitware-archive-keyring.gpg] https://apt.kitware.com/ubuntu/ jammy main" \
        > /etc/apt/sources.list.d/kitware.list && \
    apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y build-essential cmake libgmp-dev libmpfr-dev clang

COPY . /repo
WORKDIR /repo/build
RUN cmake ..
RUN make -j8
RUN clang++ /repo/mayhem/fuzz_split.cpp -fsanitize=fuzzer,address \
    -std=c++20 -I /repo/include/ \
    -L /repo/build/lib/feral/ -lferal \
    -Wl,-rpath,/repo/build/lib/feral/ \
    -o /fuzz

FROM ubuntu:22.04 AS package
RUN apt-get update
RUN DEBIAN_FRONTEND=noninteractive apt-get install -y libmpfr-dev
COPY --from=builder /repo/build/bin/feral /
COPY --from=builder /repo/build/lib/* /deps/
COPY --from=builder /fuzz /fuzz_split
ENV LD_LIBRARY_PATH=/deps
