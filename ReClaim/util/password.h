#pragma once
#include <string>
#include <random>
#include <cstdint>
#include <regex>

std::string pad(uint64_t hash) {
    std::string result = std::to_string(hash);

    while (result.length() < 10) {
        result = "0" + result;
    }

    return result;

}

uint64_t generateSalt() {
    static std::random_device rd;
    static std::mt19937_64 generator(rd());

    std::uniform_int_distribution<uint64_t>
        distribution(0, 1000000006);

    return distribution(generator);
}

std::string hashing(std::string password, uint64_t salt) {
    uint64_t Modulus = 1000000007;  //1,000,000,007
    uint64_t H1 = salt;
    int saltOffset = 17;
    uint64_t H2 = (salt + saltOffset) % Modulus;
    int H1Multiplier = 31;
    int H2Multiplier = 37;
    int H1MixingMultiplier = 79;
    int H2MixingMultiplier = 83;
    int MixingRounds = 3;

    for (int i = 0; i < password.size(); i++) {
        H1 = (H1 * H1Multiplier + password[i] + H2) % Modulus;
        H2 = (H2 * H2Multiplier + password[i] + H1) % Modulus;
    }

    for (int i = 1; i <= MixingRounds; i++) {
        H1 = ((H1*H1) + H2 * H1MixingMultiplier) % Modulus;
        H2 = ((H2*H2) + H1 * H2MixingMultiplier) % Modulus;
    }

    std::string finalHash = pad(H1) + pad(H2);

    return finalHash;

}

bool verifyPassword(std::string password, uint64_t salt, std::string storedHash) {
    return hashing(password, salt) == storedHash;
}


bool checkPassword (std::string password){

    std::regex pattern (
        R"(^(?=.*[a-zA-Z])(?=.*[0-9])(?=.*[!@#$%^&*]).{8,}$)"
    );

    return std::regex_match(password, pattern);

}