FROM ubuntu:22.04

# Install required packages
RUN apt-get update && \
    apt-get install -y \
    build-essential \
    cmake \
    && rm -rf /var/lib/apt/lists/*

# Set the working directory
WORKDIR /src

# Default command: bash shell
CMD ["/bin/bash"]