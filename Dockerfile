# Dockerfile for testing 'airformat' attribute plugin

FROM base

ARG ARCH=native
ARG VERSION=13

# from build-time to runtime
ENV ARCH=${ARCH}
ENV VERSION=${VERSION}
 
WORKDIR /home/app

COPY . /home/app/

CMD make
# CMD ["make", "ARCH=${ARCH}", "VERSION=${VERSION}"]