all:
	docker run --platform linux/amd64 -it -v "$$(pwd)":/home/user -w /home/user debian-gcc
build:
	docker build --platform linux/amd64 -t debian-gcc .