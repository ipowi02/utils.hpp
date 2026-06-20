#ifndef UTILS_HPP_
#define UTILS_HPP_

#include <vector>
#include <variant>
#include <iostream>
#include <fstream>
#include <iterator>
#include <sstream>
#include <format>
#include <string>
#include <source_location>
std::string slurp_file(const std::string& filename);
std::vector<std::string> split_ws(const std::string &input);

// Cursor, and simple text parsing utilities.
struct Cursor {
     size_t pos;
     size_t line;
     size_t col;
     Cursor();
};

class Source {
private:
     std::string data;
public:
     Cursor cur;

     Source();
     
     Source(const std::string& s);
     Source(std::string&& s);

     char peek(size_t offset = 0) const;
     char next();
     char skip(size_t n = 1);
     
     bool eof() const;
     explicit operator bool();
     
     void skip_ws();
     bool match(const std::string& lit);
     std::string read_word();

     void crash(const std::string& msg = "");
     
     template <typename... Args>
     void crashf(std::format_string<Args...> fmt, Args&&... args);
};


/************/
#ifdef UTILS_IMPL
/************/

void log(const std::string& message, std::source_location location = std::source_location::current()) {
     std::clog << location.file_name() << ':' << location.line() << ':' << location.column() << message << '\n';
}

std::string slurp_file(const std::string& filename) {
     std::ifstream f(filename);
     if(!f) [[unlikely]] {
       return "";
     }
     std::string s{};
     // memory reservation for big files
     f.seekg(0, std::ios::end);
     s.reserve(f.tellg());
     f.seekg(0, std::ios::beg);

     s.assign((std::istreambuf_iterator(f)),
	      std::istreambuf_iterator<char>());
     f.close();
     return s;
}

std::vector<std::string> split_ws(const std::string &input) { 
     std::istringstream buffer(input);
     std::vector<std::string>ret((std::istream_iterator<std::string>(buffer)), 
				  std::istream_iterator<std::string>());
     return ret;
}


Cursor::Cursor(): pos(0), line(1), col(1) {}


Source::Source(): cur(Cursor()), data("") {}

Source::Source(const std::string& s): data(s), cur(Cursor()) {}
Source::Source(std::string&& s): data(std::move(s)), cur(Cursor()) {}

char Source::peek(size_t offset) const {
     size_t i = cur.pos + offset;
     if (i >= data.size()) return 0;
     return data[i];
}

char Source::next() {
     char c = peek();
     if (!c) return 0;
	  
     cur.pos++;
     if (c == '\n') {
	  cur.line++;
	  cur.col = 1;
     } else cur.col++;

     return c;
}

char Source::skip(size_t n) {
     if (n == 0) return 0;
     char last = 0;
     while (n-- && peek() != 0) {
	  last = next();
     }
     return last;
}

bool Source::eof() const {
     return cur.pos >= data.size();
}
Source::operator bool() {
     return !eof();
}


void Source::skip_ws() {
     while (!eof() && std::isspace(peek())) {
	  next();
     }
}

bool Source::match(const std::string& lit) {
     skip_ws();
     size_t start = cur.pos;

     for (char c : lit) {
	  if (peek() != c) {
	       cur.pos = start;
	       return false;
	  }
	  next();
     }
     return true;
}

void Source::crash(const std::string& msg) {
     if (msg.empty()) {
	  log("ERROR: Some error occured.");
	  exit(1);
     } else {
	  log("ERROR: " + msg);
	  exit(1);
     }
}

template <typename... Args>
void Source::crashf(std::format_string<Args...> fmt, Args&&... args) {
    crash(std::format(fmt, std::forward<Args>(args)...));
}

std::string Source::read_word() {
     std::string token{};
     token.reserve(32);
     while (!eof() && !isspace(peek())) {
	  token += next();
     }
     return token;
}

#endif // UTILS_IMPL

#endif // UTILS_HPP_


