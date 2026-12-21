1. Raw Ethernet / IP Frame Inspector (AF_PACKET on Linux)
Open a raw socket (socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))) and parse bytes directly with packed structs or manual offset reads—no OS TCP/IP stack in the middle.

What you build: Decode Ethernet headers (MACs, EtherType), ARP requests/replies, IPv4 headers/checksums, and ICMP/TCP/UDP headers.

What it forces you to learn: Network byte order (htons/ntohs), alignment/padding bugs, and why tcpdump sees what it sees.

Scope check: Read-only first; injecting crafted frames is a good second milestone.

2. Minimal TUN/TAP Responder (ICMP Echo + ARP)
Attach to a virtual network interface (TUN for Layer 3 IP packets, TAP for Layer 2 Ethernet frames) and answer traffic yourself.

What you build: Reply to ARP queries (TAP) and compute/return ICMP Echo Reply packets (ping) with corrected IP/ICMP checksums.

What it forces you to learn: Checksum math (ones'-complement sum), TTL handling, MTU/fragmentation edge cases, and bidirectional packet framing.

3. Single-File DNS Wire Parser & Resolver
Skip getaddrinfo() and build UDP DNS queries/responses byte-by-byte on a raw AF_INET / SOCK_DGRAM socket.

What you build: Encode domain names into length-prefixed labels, handle compression pointers (0xC0 offsets), parse A/AAAA/CNAME records, and respect TTLs.

What it forces you to learn: Variable-length wire formats, amplification/truncation (TC bit), and UDP timeout/retry behavior.
