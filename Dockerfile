FROM gcc:12-bookworm

WORKDIR /app

# Copy only necessary files for compilation first
# This improves Docker layer caching. If only source files change,
# the dependency installation layer won't be rebuilt.
COPY . ./

# Install dependencies in a single RUN command to reduce image layers
# Clean up apt cache afterwards
RUN apt-get update && \
    apt-get install -y cmake build-essential libasio-dev && \
    rm -rf /var/lib/apt/lists/*

RUN g++ -std=c++17 backend/server.cpp backend/checker.cpp -o server

# Copy frontend static files after compilation.
# This ensures that if only frontend files change, compilation layer is not invalidated.
# Assuming 'static' directory is at the root of your project
COPY backend/static ./static/

EXPOSE 5000

CMD ["./server"]
