#pragma once

#include <arpa/inet.h>
#include <cerrno>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <net/if.h>
#include <string>
#include <sys/socket.h>
#include <system_error>
#include <unistd.h>
#include <utility>

class RawSocket {
  public:
	RawSocket() {
		fd = ::socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
		if (fd < 0) {
			throw std::system_error(errno, std::generic_category(), "socket");
		}
	}
	explicit RawSocket(const std::string &iface) : RawSocket() {
		unsigned int ifindex = ::if_nametoindex(iface.c_str());
		if (ifindex == 0) {
			throw std::system_error(
					errno != 0 ? errno : ENODEV,
					std::generic_category(),
					"if_nametoindex(" + iface + ")"
			);
		}

		struct sockaddr_ll sll{};
		sll.sll_family	 = AF_PACKET;
		sll.sll_protocol = htons(ETH_P_ALL);
		sll.sll_ifindex	 = static_cast<int>(ifindex);

		if (::bind(fd,
					reinterpret_cast<const struct sockaddr *>(&sll),
					sizeof(sll)) < 0) {
			throw std::system_error(errno, std::generic_category(), "bind");
		}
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
};
