#ifndef CHECKER_H
#define CHECKER_H

#include <string>

std::string checkPassword(const std::string &password);
int calculateStrength(const std::string &password);
std::string giveFeedback(int strength);

#endif