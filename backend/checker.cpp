#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <fstream>

using namespace std;

// Function to check if the password is in the rockyou.txt file (line-by-line check)
bool isPasswordCompromised(const string &password) {
    // ifstream file((std::filesystem::current_path()))
    ifstream file("backend/rockyou.txt");  // Assuming the rockyou.txt file is in the same directory
    string line;

    while (getline(file, line)) {
        if (line == password) {
            return true;  // Password found in the list
        }
    }
    return false;  // Password not found
}

// Function to check for uppercase letters
bool hasUpperCase(const string &password) {
    return any_of(password.begin(), password.end(), ::isupper); // This returns true if any character in the password is uppercase
}

// Function to check for lowercase letters
bool hasLowerCase(const string &password) {
    return any_of(password.begin(), password.end(), ::islower); // This returns true if any character in the password is lowercase
}

// Function to check for digits
bool hasDigit(const string &password) {
    return any_of(password.begin(), password.end(), ::isdigit); // This returns true if any character in the password is a digit
}

// Function to count special characters
int countSpecialChars(const string &password) {
    string specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.~`<>?/";
    return count_if(password.begin(), password.end(), [&](char c) {
        return specialChars.find(c) != string::npos;
    }); // This counts the special characters in the password
}

// Function to check if password is common
bool isCommonPassword(const string &password) {
    vector<string> weakPasswords = {"123456", "password", "qwerty", "letmein", "admin", "welcome", "abc123", "0000"};
    return find(weakPasswords.begin(), weakPasswords.end(), password) != weakPasswords.end();
}

// Function to calculate password strength and percentage
int calculateStrength(const string &password) {
    int score = 0;
    
    if (password.length() >= 10) score += 2;
    if (password.length() < 10) score -= 1;
    if (password.length() >= 12) score += 2;
    if (hasUpperCase(password)) score += 2;
    if (!hasUpperCase(password)) score -= 1;
    if (hasLowerCase(password)) score += 2;
    if (!hasLowerCase(password)) score -= 1;
    if (hasDigit(password)) score += 2;
    if (!hasDigit(password)) score -= 1;

    // Count special characters and assign points accordingly
    int specialCount = countSpecialChars(password);
    if (specialCount > 0) score += 2; // At least one special character gives 2 points
    if (specialCount >= 3) score += 1; // Extra point for having 3 or more special characters
    if (specialCount >= 5) score += 2; // Another point for 5 or more
    if (specialCount < 1) score -= 1; // Penalize if no special characters

    if (isCommonPassword(password)) score -= 5; // Penalize for weak password
    
    std::cout << "Score: " << score << std::endl;

    score = max(score, 0); // Ensure score is not negative

    std::cout << "Score: " << score << std::endl;

    return min(score, 15); // Cap the score at 15
}

// Function to give feedback based on score and percentage
string giveFeedback(int score) {
    const int maxScore = 15;
    double percentage = (static_cast<double>(score) / maxScore) * 100;


    // Create an ostringstream to format the percentage properly
    ostringstream oss;
    oss << fixed << setprecision(0) << percentage;  // Format the percentage to 0 decimal place

    string result = "Password has not been compromised. \nPassword Strength Score: " + oss.str() + "%\n";
    

    if (score < 8)
        result += "Weak: Consider making your password longer and adding special characters.";
    else if (score < 11)
        result += "Moderate: Add more variety in characters to strengthen it.";
    else if (score < 14)
        result += "Strong: Good job! Your password is secure, but add more special characters for extra safety.";
    else
        result += "Very Strong: Perfect! Your password is very secure.";
    
    return result;
}

// Function to check the password against rockyou.txt and calculate strength if not compromised
string checkPassword(const string &password) {
    if (isPasswordCompromised(password)) {
        return "Password has been compromised! Please choose a different one!";
    }

    // If not compromised, proceed with strength calculation
    int strength = calculateStrength(password);
    return giveFeedback(strength);
}