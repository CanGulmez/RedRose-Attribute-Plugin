# Dockerfile for testing 'airformat' attribute plugin

FROM base

ARG ARCH=native
ARG VERSION=13
 
WORKDIR /home/app

COPY . /home/app/

CMD make ARCH=${ARCH} VERSION=${VERSION}
# CMD ["make", "ARCH=native", "VERSION=13"]