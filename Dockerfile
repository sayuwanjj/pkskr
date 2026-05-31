
FROM ubuntu:22.04 AS builder
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .
WORKDIR /app/build
RUN cmake .. && make -j$(nproc)
RUN ctest --output-on-failure

FROM ubuntu:22.04

WORKDIR /app

COPY --from=builder /app/build/sorting_visualizer ./sorting_visualizer

ENTRYPOINT ["./sorting_visualizer"]
CMD []