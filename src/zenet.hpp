#if defined(_WIN32)
#include <winsock2.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif
#include <string>

#define LOOK(PORT)                                                             \
  if (!server.createSocket()) {                                                \
    std::cerr << "Failed to create socket\n";                                  \
    return 1;                                                                  \
  }                                                                            \
  if (!server.bind(PORT)) {                                                    \
    std::cerr << "Failed to bind\n";                                           \
    return 1;                                                                  \
  }                                                                            \
  if (!server.listen()) {                                                      \
    std::cerr << "Failed to listen\n";                                         \
    return 1;                                                                  \
  }                                                                            \
  std::cout << "Server listening on port " << PORT << "...\n";                 \
  ZenetSocket client = server.accept();                                        \
  std::cout << "Client connected!\n";

#define SEND(name)                                                             \
  std::string msg;                                                             \
  std::cout << name << ": ";                                                   \
  std::getline(std::cin, msg);                                                 \
  if (msg.empty())                                                             \
    continue;                                                                  \
  std::string full_msg = name + ":" + msg;                                           \
  client.send(full_msg + "\n");

#define RECV(from)                                                             \
  int bytes = client.recv(buffer, sizeof(buffer) - 1);                         \
  if (bytes > 0) {                                                             \
    buffer[bytes] = '\0';                                                      \
    std::cout << from << "-> " << buffer << "\n";                              \
  }

struct ZenetSocket {
#if defined(_WIN32)
  SOCKET sock;
  ZenetSocket acceptWin();
  bool initWin();
  void cleanupWin();
  ZenetSocket() : sock(INVALID_SOCKET) {}
  ~ZenetSocket() { cleanupWin(); }
  // ZenetSocket(SOCKET sock) : sock(sock) {};
#else
  int sock;
  ZenetSocket() : sock(-1) {}
  ZenetSocket acceptUnix();
  // ~ZenetSocket(){ close(); }
  // ZenetSocket(int sock) : sock(sock) {};
#endif

  bool createSocket();
  bool bind(unsigned short port);
  bool listen();

  ZenetSocket accept();
  bool connect(const std::string &ip, unsigned short port);

  int send(const std::string &message);
  int recv(char *buffer, int size);
  void close();
  bool isValid() const;
};
