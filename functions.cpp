#include "functions.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#define PEAK_THRESHOLD 0.7

std::string make_string_from_file(const std::string &in_file_name) {
  std::string line, temp_big_string{};
  std::ifstream in_file(in_file_name);
  if (!in_file) {
    std::cout << "Unable to open " << in_file_name << " file\n";
    return "";
  }
  while (std::getline(in_file, line)) {
    for (long int i = 0; i < (long int)line.size(); i++) {
      if (isalpha(line[i])) {
        line[i] = tolower(line[i]);
        temp_big_string += line[i];
      }
    }
  }
  return temp_big_string;
}

std::string read_key_from_file(std::string &key_file_name) {
  std::string key;
  std::ifstream key_file(key_file_name);
  if (key_file) {
    std::getline(key_file, key);
    key_file.close();
    return key;
  } else {
    std::cout << "Unable to open " << key_file_name << " file\n";
  }
  return "";
}

void encode_line(std::string &line, const std::string &key,
                 std::size_t &offset) {
  long int current_character = 0;
  for (long int i = 0; i < (long int)line.size(); i++) {
    if (isalpha(line[i])) {
      current_character =
          (tolower(line[i]) - 'a' + tolower(key[offset % key.size()]) - 'a') %
              26 +
          'a';
      (isupper(line[i])) ? line[i] = toupper(current_character)
                         : line[i] = current_character;
      offset++;
    }
    current_character = 0;
  }
}

void encode(const std::string &in_file_name, const std::string &out_file_name,
            std::string &key_file_name) {
  std::ifstream in_file(in_file_name);
  std::ofstream out_file(out_file_name);
  std::string key = read_key_from_file(key_file_name), out_line;
  std::size_t offset = 0;
  if (!out_file || !in_file) {
    std::cout << "Unable to open out or in file";
    return;
  }
  while (std::getline(in_file, out_line)) {
    encode_line(out_line, key, offset);
    out_file << out_line << std::endl;
  }
  out_file.close();
  in_file.close();
  std::cout << "Encoding successful!\n";
}

void decode_line(std::string &line, std::string &key, std::size_t &offset) {
  long int current_character = 0;
  for (long int i = 0; i < (long int)line.size(); i++) {
    if (isalpha(line[i])) {
      current_character =
          (tolower(line[i]) - 'a' - (tolower(key[offset % key.size()]) - 'a'));
      current_character =
          (current_character < 0) ? current_character + 26 : current_character;
      current_character = current_character % 26 + 'a';
      (isupper(line[i])) ? line[i] = toupper(current_character)
                         : line[i] = current_character;
      offset++;
    }
    current_character = 0;
  }
}

void decode_with_key(const std::string &in_file_name,
                     const std::string &out_file_name,
                     std::string &key_file_name) {
  std::ifstream in_file(in_file_name);
  std::ofstream out_file(out_file_name);
  std::string key = read_key_from_file(key_file_name), out_line;
  std::size_t offset = 0;
  if (!out_file || !in_file) {
    std::cout << "Unable to open out or in file";
    return;
  }
  while (std::getline(in_file, out_line)) {
    decode_line(out_line, key, offset);
    out_file << out_line << std::endl;
  }
  out_file.close();
  in_file.close();
  std::cout << "Decoding successful!\n";
}

std::vector<long int>
find_visible_peaks(std::vector<long int> &number_of_coincidences) {
  std::vector<long int> visible_peaks;
  for (long int i = 1; i < (long int)number_of_coincidences.size() - 1; i++) {
    double temp_1 =
        1.0 * number_of_coincidences[i - 1] / number_of_coincidences[i];
    double temp_2 =
        1.0 * number_of_coincidences[i + 1] / number_of_coincidences[i];

    if (temp_1 < PEAK_THRESHOLD && temp_2 < PEAK_THRESHOLD) {
      visible_peaks.push_back(i + 1);
    }
  }
  return visible_peaks;
}

std::vector<long int> find_distances(std::vector<long int> &peaks) {
  std::vector<long int> distances;
  for (long int i = 1; i < (long int)peaks.size(); i++) {
    distances.push_back(peaks[i] - peaks[i - 1]);
  }
  return distances;
}

long int most_common_distance(std::vector<long int> &peaks) {
  std::vector<long int> distances = find_distances(peaks);
  std::map<long int, long int> distances_map;
  for (auto &i : distances) {
    distances_map[i]++;
  }
  long int max = 0, max_index = 0;
  for (auto &i : distances_map) {
    if (i.second > max) {
      max = i.second;
      max_index = i.first;
    }
  }
  return max_index;
}

long int find_key_length(std::string &text) {
  long int index_of_coincidence = 0;
  std::vector<long int> number_of_coincidences;
  for (long int i = 1; i < (long int)text.size() / 2; i++) {
    for (long int j = i; j < (long int)text.size(); j++) {
      if (text[j] == text[j - i]) {
        index_of_coincidence++;
      }
    }
    number_of_coincidences.push_back(index_of_coincidence);
    index_of_coincidence = 0;
  }
  std::vector<long int> peaks = find_visible_peaks(number_of_coincidences);
  return most_common_distance(peaks);
}

static const double ENGLISH_FREQ[26] = {
    0.08167, 0.01492, 0.02782, 0.04253, 0.12702, 0.02228, 0.02015,
    0.06094, 0.06966, 0.00153, 0.00772, 0.04025, 0.02406, 0.06749,
    0.07507, 0.01929, 0.00095, 0.05987, 0.06327, 0.09056, 0.02758,
    0.00978, 0.02360, 0.00150, 0.01974, 0.00074
};
 
/**
 * Dla danego podciągu szyfrogramu testuje wszystkie 26 możliwych przesunięć klucza
 * i wybiera to, które po odszyfrowania daje rozkład częstości liter najbardziej
 * zbliżony do angielskiego (minimalna wartość chi-kwadrat).
 *
 * Jest to znacznie lepsze niż zakładanie, że najczęstsza litera to zawsze 'e',
 * co zawodzi przy krótkich podciągach.
 */
char find_key_letter(std::vector<char> &characters) {
    int counts[26] = {};
    int total = (int)characters.size();
    for (char c : characters) {
        counts[c - 'a']++;
    }
 
    double best_chi2 = std::numeric_limits<double>::max();
    int best_shift = 0;
 
    for (int shift = 0; shift < 26; shift++) {
        double chi2 = 0.0;
        for (int c = 0; c < 26; c++) {
            int plain_c = (c - shift + 26) % 26;
            double expected = ENGLISH_FREQ[plain_c] * total;
            double diff = counts[c] - expected;
            chi2 += (diff * diff) / expected;
        }
        if (chi2 < best_chi2) {
            best_chi2 = chi2;
            best_shift = shift;
        }
    }
    return 'a' + best_shift;
}

std::string find_key(std::string &text, long int key_length) {
  std::map<long int, std::vector<char>> sub_strings_key;
  std::string key;
  for (long int i = 0; i < key_length; i++) {
    for (long int j = i; j < (long int)text.size(); j += key_length) {
      sub_strings_key[i].push_back(text[j]);
    }
  }
  for (long int i = 0; i < key_length; i++) {
    key.push_back(find_key_letter(sub_strings_key[i]));
  }
  return key;
}

void decode_without_key(const std::string &in_file_name,
                        const std::string &out_file_name,
                        std::string &key_file_name) {
  if (key_file_name.empty()) {
    key_file_name = "found_key.txt";
    std::cout << "No key file specified, saving key to: " << key_file_name
              << "\n";
  }

  std::string big_string = make_string_from_file(in_file_name), key;
  std::cout << "Finding key length..." << std::endl;
  long int key_length = find_key_length(big_string);
  std::cout << "Key length found!" << std::endl;
  std::cout << "Key length is: " << key_length << std::endl;
  std::cout << "Finding key..." << std::endl;
  key = find_key(big_string, key_length);
  for (int i = 0; i < (int)key.length(); i++)
    key[i] = toupper(key[i]);
  std::cout << "Key found!" << std::endl;
  std::cout << "Key is: " << key << std::endl;
  std::ofstream key_file(key_file_name);
  if (!key_file) {
    std::cout << "Unable to open " << key_file_name << " file\n";
    return;
  }
  key_file << key;
  key_file.close();
  std::cout << "Decoding..." << std::endl;
  decode_with_key(in_file_name, out_file_name, key_file_name);
  std::cout << "Breaking successful!" << std::endl;
}