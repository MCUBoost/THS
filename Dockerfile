FROM ubuntu:22.04

ARG CMAKE_VERSION=v4.2.4

# 1. Update apt package index
RUN apt-get update

# 2. Install essential packages
RUN apt-get install -y --no-install-recommends \
    ca-certificates \
    git \
    build-essential \
    libssl-dev \
    libcurl4-openssl-dev \
    libncurses5-dev \
    libjsoncpp-dev
 

# 3. Install Python3 and pip (if not already present)
RUN apt-get install -y --no-install-recommends \
    python3 \
    python3-pip \
    python3-venv \
    libpython3.10

# 4. Install CMake from source
RUN apt-get install -y --no-install-recommends \
    cmake

RUN apt-get purge -y git \
    && apt-get autoremove -y \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /ths-project
COPY . /ths-project

RUN chmod +x ./scripts/bpm_installer.sh \
    && ./scripts/bpm_installer.sh
    
CMD ["/bin/bash"]
