#ifndef GAMESUPPORTHEADER
#define GAMESUPPORTHEADER
#include <exception>
#include <string>

class GameException : public std::exception {
private:
    std::string message;
public:
    explicit GameException(const std::string& msg) : message(msg) {}
    virtual ~GameException() throw() {}
    virtual const char* what() const throw() { return message.c_str(); }
};

std::string intToString(int value);
#endif
