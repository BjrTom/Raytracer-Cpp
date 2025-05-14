/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Exceptions
*/

#ifndef EXCEPTIONS_HPP_
#define EXCEPTIONS_HPP_

#include <exception>
#include <string>

class FileError: public std::exception {
    public:
        FileError(const std::string &msg): _str("File: " + msg) {}
        const char *what() const throw() override { return _str.c_str(); }
    private:
        std::string _str;
};
class ParseError: public std::exception {
    public:
        ParseError(const std::string &msg): _str("Parse: " + msg) {}
        const char *what() const throw() override { return _str.c_str(); }
    private:
        std::string _str;
};

#endif /* !EXCEPTIONS_HPP_ */
