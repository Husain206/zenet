#include "zenet.hpp"
#include <iostream>
#include <string>

#define PORT 6969

int main() {
  ZenetSocket server;

#if defined(_WIN32)
  if (!server.initWin()) {
    std::cerr << "Failed to initialize WinSock\n";
    return 1;
  }
#endif

  LOOK(PORT);

  std::string name;
  std::cout << "enter your name: ";
  std::getline(std::cin, name);
  
  char buffer[1024];
  for (;;) {
    SEND(name);
    RECV("received from client");
  }
  client.close();
  server.close();

  return 0;
}
