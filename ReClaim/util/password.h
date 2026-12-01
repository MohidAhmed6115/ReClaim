#pragma once


std::string pad(uint64_t hash); 


uint64_t generateSalt();

std::string hashing(std::string password, uint64_t salt);


bool verifyPassword(std::string password, uint64_t salt, std::string storedHash);



bool checkPassword (std::string password);
