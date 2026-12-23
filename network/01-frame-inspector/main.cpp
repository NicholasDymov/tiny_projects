#include "raw_socket.hpp"
#include <cstddef>
#include <exception>
#include <iostream>
#include <linux/if_packet.h>
#include <optional>
#include <sys/socket.h>
#include <vector>

void capture(const RawSocket &sock) {
	std::vector<std::byte> buf(1 << 16);
	sockaddr_ll			   addr{};
	socklen_t			   addr_len = sizeof(addr);
	ssize_t				   cnt		= ::recvfrom(
			sock.get_fd(),
			buf.data(),
			buf.size(),
			0,
			reinterpret_cast<sockaddr *>(&addr),
			&addr_len
	);
}

int main(int argc, char **argv) {
	std::optional<RawSocket> sock;
	try {
		sock = (argc < 2) ? RawSocket{} : RawSocket{argv[1]};
	} catch (const std::exception &e) {
		std::cout << e.what() << '\n';
		return 1;
	}
	std::cerr << "fd: " << sock->get_fd() << '\n';
	return 0;
}
