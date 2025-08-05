# Dockerfile for testing 'airformat' attribute plugin

ARG GCC_VERSION=latest  

FROM gcc:${GCC_VERSION}

WORKDIR /app
COPY . /app/

CMD ["make"]
