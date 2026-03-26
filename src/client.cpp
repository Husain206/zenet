#include "zenet.hpp"
#include <iostream>
#include <string>

#define PORT 6969

int main() {
  ZenetSocket client;

#if defined(_WIN32)
  if (!client.initWin()) {
    std::cerr << "Failed to initialize WinSock\n";
    return 1;
  }
#endif

  if (!client.createSocket()) {
    std::cerr << "Failed to create socket\n";
    return 1;
  }

  if (!client.connect("127.0.0.1", PORT)) {
    std::cerr << "Failed to connect to server\n";
    return 1;
  }

  std::string name;
  std::cout << "enter your name: ";
  std::getline(std::cin, name);

  char buffer[1024];
  while (true) {
    SEND(name);
    RECV("received from server");
  }

  client.close();
  return 0;
}
