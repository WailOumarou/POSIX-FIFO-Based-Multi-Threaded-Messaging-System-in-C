FROM gcc:latest

WORKDIR /app
COPY sohbet.c Makefile ./
RUN make

ENTRYPOINT ["./sohbet"]
