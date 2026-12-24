FROM ubuntu:24.04 AS build
RUN apt-get update && apt-get install -y --no-install-recommends g++ cmake make
WORKDIR /src
COPY . .
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build build \
 && ctest --test-dir build --output-on-failure

FROM ubuntu:24.04
COPY --from=build /src/build/kv_cache_test /usr/local/bin/
USER nobody
CMD ["kv_cache_test"]
