#pragma once

#include <unistd.h>
#include <utility>

class RawSocket {
  public:
	RawSocket() : RawSocket(open_raw_socket()) {
		::bind(...);
	}
	RawSocket(const RawSocket &other)			 = delete;
	RawSocket &operator=(const RawSocket &other) = delete;
	RawSocket(RawSocket &&other) noexcept : fd(std::exchange(other.fd, -1)) {}
	RawSocket &operator=(RawSocket &&other) noexcept {
		if (this != &other) {
			if (fd >= 0) ::close(fd);
			fd = std::exchange(other.fd, -1);
		}
		return *this;
	}
	~RawSocket() {
		if (fd >= 0) ::close(fd);
	}

	int get_fd() const noexcept {
		return fd;
	}

  private:
	int fd;

	explicit RawSocket(int raw_fd) : fd(raw_fd) {}
	static open_raw_socket() {}
};
