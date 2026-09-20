FROM ubuntu:24.04

# dependencies for TestU01
RUN \
    apt-get update \
    && apt-get install -y \
        build-essential \
        libtool \
        m4 \
        automake

# util
RUN \
    apt-get update \
    && apt-get install -y \
        software-properties-common \
        curl \
        git
