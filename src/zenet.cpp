#include "zenet.hpp"
#include <cstdio>
#include <iostream>

#if defined(_WIN32)

bool ZenetSocket::initWin() {

  WSAData wsadata;

  int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
  if (res != 0) {
    return false;
  }
  return true;
}

void ZenetSocket::cleanupWin() { WSACleanup(); }

bool ZenetSocket::createSocket() {
  WSAData wsadata;

  sock = ::socket(AF_INET, SOCK_STREAM, 0);
  if (sock == INVALID_SOCKET) {
    std::cerr << "invalid socket, error: " << WSAGetLastError();
    return false;
  }
  return sock != INVALID_SOCKET;
}

bool ZenetSocket::bind(unsigned short port) {
  sockaddr_in addr;

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(port);

  return ::bind(sock, (SOCKADDR *)&addr, sizeof(addr)) != SOCKET_ERROR;
}

bool ZenetSocket::listen()

{
  return ::listen(sock, SOMAXCONN) != SOCKET_ERROR;
}

ZenetSocket ZenetSocket::acceptWin() {
  ZenetSocket client;
  sockaddr_in client_addr{};
  int len = sizeof(client_addr);
  client.sock = ::accept(sock, (SOCKADDR *)&client_addr, &len);
  if (client.sock == INVALID_SOCKET) {
    std::cerr << "accept failed, error: " << WSAGetLastError() << "\n";
  }
  return client;
}

bool ZenetSocket::connect(const std::string &ip, unsigned short port) {
  sockaddr_in addr;

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr(ip.c_str());
  addr.sin_port = htons(port);

  return ::connect(sock, (SOCKADDR *)&addr, sizeof(addr)) != SOCKET_ERROR;
}

int ZenetSocket::send(const std::string &message) {
  int bytesSent = ::send(sock, message.c_str(), message.size(), 0);
  if (bytesSent < 0)
    perror("send failed");
  return bytesSent;
}

int ZenetSocket::recv(char *buffer, int size) {
  int bytesReceived = ::recv(sock, buffer, size, 0);
  if (bytesReceived < 0)
    perror("recv failed");
  return bytesReceived;
}
void ZenetSocket::close() {
  if (sock != INVALID_SOCKET) {
    closesocket(sock);
    sock = INVALID_SOCKET;
  }
}

bool ZenetSocket::isValid() const { return sock != INVALID_SOCKET; }

#else
bool ZenetSocket::createSocket() {
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return false;
  }
  int opt = 1;
  setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  // setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (int[]){1}, sizeof(int));

  return true;
}

bool ZenetSocket::bind(unsigned short port) {
  sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (::bind(sock, (sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Bind failed");
    return false;
  }
  return true;
}

bool ZenetSocket::listen() {
  if (::listen(sock, SOMAXCONN) < 0) {
    perror("listen failed");
    return false;
  }
  std::cout << "Listening on socket...\n";
  return true;
}

ZenetSocket ZenetSocket::acceptUnix() {
  ZenetSocket client;
  sockaddr_in client_addr{};
  socklen_t len = sizeof(client_addr);
  client.sock = ::accept(sock, (sockaddr *)&client_addr, &len);
  if (client.sock < 0) {
    perror("accept failed");
  }
  return client;
}

bool ZenetSocket::connect(const std::string &ip, unsigned short port) {
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);

  if (::inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
    std::cerr << "Invalid address / Not supported\n";
    return false;
  }
  return (::connect(sock, (sockaddr *)&addr, sizeof(addr)) == 0);
}

int ZenetSocket::send(const std::string &message) {
  int bytesSent = ::send(sock, message.c_str(), message.size(), 0);
  if (bytesSent < 0)
    perror("send failed");
  return bytesSent;
}

int ZenetSocket::recv(char *buffer, int size) {
  int bytesReceived = ::recv(sock, buffer, size, 0);
  if (bytesReceived < 0)
    perror("recv failed");
  return bytesReceived;
}

void ZenetSocket::close() {
  if (sock >= 0) {
    ::close(sock);
    sock = -1;
  }
}

bool ZenetSocket::isValid() const { return sock >= 0; }

#endif

ZenetSocket ZenetSocket::accept() {
#if defined(_WIN32)
  return acceptWin();
#else
  return acceptUnix();
#endif
}


