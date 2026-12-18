# ==========================================
# STAGE 1: BUILD ENVIRONMENT
# ==========================================
FROM ubuntu:22.04 AS builder

# Prevent interactive prompts during apt-get
ENV DEBIAN_FRONTEND=noninteractive

# Install C++ Build Tools, OpenSSL, and Node.js 20 LTS for pre-bundling
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libssl-dev \
    curl \
    ca-certificates \
    && curl -fsSL https://deb.nodesource.com/setup_20.x | bash - \
    && apt-get install -y nodejs \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# 1. Install npm dependencies (skip postinstall until scripts/ is copied)
COPY package*.json ./
RUN npm install --ignore-scripts

# 2. Copy source code and static assets
COPY . .

# 3. Pre-bundle vendor modules into render/dist/
RUN node scripts/bundle-vendor.js

# 4. Build the NovaCPP executable in Release mode
RUN rm -rf build && \
    cmake -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build --config Release --parallel


# ==========================================
# STAGE 2: PRODUCTION RUNTIME (HARDENED)
# ==========================================
FROM ubuntu:22.04 AS runner

ENV DEBIAN_FRONTEND=noninteractive

# Install only runtime OpenSSL, CA certificates, and curl for healthchecks
RUN apt-get update && apt-get install -y \
    libssl3 \
    ca-certificates \
    curl \
    && rm -rf /var/lib/apt/lists/*

# Security: Create unprivileged system user and group
RUN groupadd -g 10001 nova && \
    useradd -u 10001 -g nova -s /bin/false -m nova

WORKDIR /home/nova/app

# Copy compiled Linux binary from builder stage
COPY --from=builder /app/build/NovaCPP ./NovaCPP

# Copy static assets (including pre-bundled render/dist/) and branding
COPY --from=builder /app/render ./render
COPY --from=builder /app/src/assets ./src/assets

# Pre-create data directory with correct ownership for SQLite WAL persistence
# (Attach a Railway Volume to /home/nova/app/data in Railway dashboard if persistence is needed)
RUN mkdir -p /home/nova/app/data && chown -R nova:nova /home/nova/app

ENV PORT=8080
USER nova:nova
EXPOSE 8080

# Forward SIGTERM directly to the process for graceful shutdown
STOPSIGNAL SIGTERM

# Native healthcheck using built-in /healthz probe
HEALTHCHECK --interval=15s --timeout=3s --start-period=3s --retries=3 \
  CMD curl -fsS http://127.0.0.1:${PORT:-8080}/healthz || exit 1

# Launch the hardened C++ server
CMD ["./NovaCPP"]
