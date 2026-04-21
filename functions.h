#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

/**
 * @brief Reads the contents of a file and returns a string with every
 * alphabetical character in lowercase.
 *
 * @param in_file_name The name of the file to read.
 * @return A string with every alphabetical character from the file in
 * lowercase.
 *
 */
std::string make_string_from_file(const std::string &in_file_name);

/**
 * @brief Reads the key from a file and returns it as a string.
 *
 * @param key_file_name The name of the file to read.
 * @return The key as a string.
 *
 */
std::string read_key_from_file(std::string &key_file_name);

/**
 * @brief Encodes a line of text using a given key and offset.
 *
 * @param line The line of text to encode.
 * @param key The key to use for encoding.
 * @param offset The offset to use for encoding.
 *
 */
void encode_line(std::string &line, const std::string &key,
                 std::size_t &offset);

/**
 * @brief Encodes a file using a given key and writes the result to another
 * file.
 *
 * @param in_file_name The name of the file to encode.
 * @param out_file_name The name of the file to write the encoded result.
 * @param keyfile_name The name of the file that contains the key.
 * @note This function uses the encode_line and read_key_from_file functions.
 *
 */
void encode(const std::string &in_file_name, const std::string &out_file_name,
            std::string &keyfile_name);

/**
 * @brief Decodes a line of text using a given key and offset.
 *
 * @param line The line of text to decode.
 * @param key The key to use for decoding.
 * @param offset The offset to use for decoding.
 *
 */
void decode_line(std::string &line, std::string &key, std::size_t &offset);

/**
 * @brief Decodes a file using a given key and writes the result to another
 * file.
 *
 * @param in_file_name The name of the file to decode.
 * @param out_file_name The name of the file to write the decoded result.
 * @param keyfile_name The name of the file that contains the key.
 * @note This function uses the decode_line and read_key_from_file functions.
 *
 */
void decode_with_key(const std::string &in_file_name,
                     const std::string &out_file_name,
                     std::string &keyfile_name);

/**
 * @brief Finds the visible peaks in a vector of integer values.
 *
 * @param number_of_coincidences A vector of integer values.
 * @return A vector of integer values that represent the visible peaks.
 *
 */
std::vector<long int> find_visible_peaks(
    std::vector<long int> &number_of_coincidences);

/**
 * @brief Finds the distances between adjacent numbers in a vector of integer
 * values.
 *
 * @param peaks A vector of integer values that represent the visible peaks.
 * @return A vector of integer values that represent the distances between
 * adjacent numbers.
 *
 */
std::vector<long int> find_distances(std::vector<long int> &peaks);

/**
 * @brief Finds the most common distance between adjacent numbers in a vector of
 * integer values.
 *
 *
 * @param peaks A vector of integer values that represent the visible peaks.
 * @return The most common distance between adjacent peaks.
 * @note This function usses the find_distances function.
 *
 */
long int most_common_distance(std::vector<long int> &peaks);

/**
 * @brief Finds the length of the key used to encode a given string of text.
 *
 * This function uses the index of coincidence method to find the most likely
 * key length. It does this by making a vector with the numbers of coincidences
 * for each shift of the text. The most common distance between the visible
 * peaks in this vector is a good estimate for the key length.
 *
 * @param text The string of text to analyze for the key length.
 * @return The length of the key.
 * @note This function uses the find_visible_peaks and most_common_distance
 * functions.
 * @warning The key length may not allways be correct.
 *
 */
long int find_key_length(std::string &text);

/**
 * @brief Creates a map of character frequencies in a given vector of
 * characters.
 *
 * This function takes a vector of characters as input and returns a map of
 * the frequencies of each character in the vector.
 *
 *
 * @param characters The vector of characters to analyze.
 * @return A map of character frequencies.
 *
 */
std::map<char, long int> make_frequency_map(std::vector<char> &characters);

/**
 * @brief Finds the most common character in a given vector of characters.
 * and then compares it's positon in the alphabet to the position of letter 'e'.
 *
 *
 * @param characters The vector of characters to analyze.
 * @return The character used to encode the characters in the imput vector.
 * @note This function uses the make_frequency_map function.
 * @warning The key letter may not allways be correct.
 */
char find_key_letter(std::vector<char> &characters);

/**
 * @brief Finds the key used to encrypt a string of text encoded using the
 * Vigenere cipher.
 *
 * This function uses frequency analysis to find the key used to encrypt a
 * string of text encoded using the Vigenere cipher. It does this by splitting
 * the text into substrings  of length key_length. It then finds the most common
 * character in each substring and compares it's position in the alphabet to the
 * position of letter 'e'. The difference between these two positions is the key
 * letter for that substring.
 *
 * @param text The encrypted text to analyze.
 * @param key_length The assumed length of the Vigenere key.
 * @return The most key uUnable to open sed to encrypt the text.
 * @note This function uses the find_key_letter function.
 * @warning the key may not allways be correct.
 *
 */
std::string find_key(std::string &text, long int key_length);

/**
 * @brief Attempts to decrypt an encrypted file without knowledge of the
 encryption key.
 *
 * This function reads in an encrypted file and attempts to determine the most
 likely key
 * used to encrypt the text, and then uses that key to decrypt the file. The
 resulting
 * plaintext is then written to an output file.

 * @param in_file_name The name of the encrypted input file.
 * @param out_file_name The name of the output file to write the decrypted text
 * to.
 * @param keyfile_name key_file_name The name of the file to write the found key
 * to.
 * @note This function uses the find_key_length, find_key and decode_with_key
 * functions.
 */
void decode_without_key(const std::string &in_file_name,
                        const std::string &out_file_name,
                        std::string &keyfile_name);
