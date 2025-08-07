# Dockerfile for testing 'airformat' attribute plugin

FROM base

ARG ARCH=native
ARG VERSION=13
 
WORKDIR /home/app

COPY . /home/app/

CMD ["make", "COMPILER=gcc", "VERSION=13"]
 