#include <string>
#include <random>
#include <cstdint>
#include <regex>

/**
 * @brief Converts a number to decimal text and pads it with leading zeros.
 * @param hash Numeric hash component to format.
 * @return The decimal string with at least 10 characters.
 */
std::string pad(uint64_t hash) 
{
    std::string result = std::to_string(hash);

    while (result.length() < 10) {
        result = "0" + result;
    }

    return result;

}
/**
 * @brief Generates a random salt candidate for password hashing.
 * @return A random integer from 0 through 1000000006, inclusive.
 */

uint64_t generateSalt() 
{
    static std::random_device rd;
    static std::mt19937_64 generator(rd());

    std::uniform_int_distribution<uint64_t>
        distribution(0, 1000000006);

    return distribution(generator);
}
/**
 * @brief Computes ReClaim's password hash using the supplied salt.
 * @param password Password to hash.
 * @param salt Salt associated with the account.
 * @return A 20-character string made from two padded hash components.
 */
std::string hashing(std::string password, uint64_t salt)

 {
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
/**
 * @brief Hashes the entered password with the account's stored salt
 *        and compares the result with the stored hash.
 * @param password Password entered at login.
 * @param salt Salt saved with the account.
 * @param storedHash Password hash saved with the account.
 * @return true if the computed hash matches the stored hash.
 */

bool verifyPassword(std::string password, uint64_t salt, std::string storedHash) 
{
    return hashing(password, salt) == storedHash;
}
/**
 * @brief Checks whether a password meets the registration rules.
 * @param password Password to check.
 * @return true if it has at least eight characters, one letter, one digit,
 *         and at least one symbol from !@#$%^&*.
 */
bool checkPassword (std::string password)
{

    std::regex pattern (
        R"(^(?=.*[a-zA-Z])(?=.*[0-9])(?=.*[!@#$%^&*]).{8,}$)"
    );

    return std::regex_match(password, pattern);

}
