#include "matching.h"
#include "tap.h"
#include <assert.h>
#include <stdlib.h>

void is_single_match(
	enum matching_algorithm algorithm,
	const char *pattern,
	const char *str,
	const char *message)
{
	int32_t res = match_words(algorithm, pattern, str);
	tap_isnt(res, INT32_MIN, message);
}

void isnt_single_match(
	enum matching_algorithm algorithm,
	const char *pattern,
	const char *str,
	const char *message)
{
	int32_t res = match_words(algorithm, pattern, str);
	tap_is(res, INT32_MIN, message);
}

void better_match(
	enum matching_algorithm algorithm,
	const char *pattern,
	const char *str1,
	const char *str2,
	const char *message)
{
	int32_t res1 = match_words(algorithm, pattern, str1);
	int32_t res2 = match_words(algorithm, pattern, str2);
	(res1 > res2 && res2 != INT32_MIN) ? tap_ok(message) : tap_not_ok(message);
	(res1 > res2 && res2 != INT32_MIN) ? tap_ok(message) : tap_not_ok(message);
}

void same_match(
	enum matching_algorithm algorithm,
	const char *pattern,
	const char *str1,
	const char *str2,
	const char *message)
{
	int32_t res1 = match_words(algorithm, pattern, str1);
	int32_t res2 = match_words(algorithm, pattern, str2);
	(res1 == res2 && res2 != INT32_MIN) ? tap_ok(message) : tap_not_ok(message);
	(res1 == res2 && res2 != INT32_MIN) ? tap_ok(message) : tap_not_ok(message);
}

void is_match(const char *pattern, const char *str, const char *message)
{
	is_single_match(MATCHING_ALGORITHM_NORMAL, pattern, str, message);
	is_single_match(MATCHING_ALGORITHM_PREFIX, pattern, str, message);
	is_single_match(MATCHING_ALGORITHM_FUZZY, pattern, str, message);
}

void isnt_match(const char *pattern, const char *str, const char *message)
{
	isnt_single_match(MATCHING_ALGORITHM_NORMAL, pattern, str, message);
	isnt_single_match(MATCHING_ALGORITHM_PREFIX, pattern, str, message);
	isnt_single_match(MATCHING_ALGORITHM_FUZZY, pattern, str, message);
}

int main(int argc, char *argv[])
{
	tap_version(14);

	/* Edge cases. */
	isnt_single_match(-1, "", "", "Invalid algorithm");
	is_match("", "", "Empty pattern and string");
	is_match("", "a", "Empty pattern, non-empty string");
	isnt_match("a", "", "Non-empty pattern, empty string");
	isnt_match("aa", "a", "Pattern longer than string");
	isnt_match("aa", "a", "Pattern longer than string");
	is_single_match(
		MATCHING_ALGORITHM_FUZZY,
		"b",
		"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
		"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
		"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaba",
		"Very long matching string");

	/* Score bonuses. */
	better_match(MATCHING_ALGORITHM_NORMAL, "a", "a", "ba", "Prefer normal matches near the start");
	better_match(MATCHING_ALGORITHM_FUZZY, "a", "a", "ba", "Prefer fuzzy matches near the start");
	better_match(MATCHING_ALGORITHM_FUZZY, "a", " a", "ba", "Prefer fuzzy matches after a break");
	better_match(MATCHING_ALGORITHM_FUZZY, "a", "bA", "ba", "Prefer fuzzy matches after changing to uppercase");
	same_match(MATCHING_ALGORITHM_FUZZY, "a", "Ba", "ba", "Don't prefer fuzzy matches after changing to lowercase");
	better_match(MATCHING_ALGORITHM_FUZZY, "aa", "aa", "aea", "Prefer matching adjacent characters");

	/* Case insensitivity. */
	is_match("o", "O", "Single Latin character, different case");
	is_match("д", "Д", "Single Cyrillic character, different case");
	is_match("ξ", "Ξ", "Single Greek character, different case");
	is_match("o", "ọ", "Single character with decomposed diacritic");

	/* Combining diacritics. */
	isnt_match("o", "ọ", "Single character with composed diacritic");
	isnt_single_match(
		MATCHING_ALGORITHM_NORMAL, "ạ", "aọ", "Decomposed diacritics, character mismatch");
	tap_todo("Needs composed character comparison");
	isnt_single_match(
		MATCHING_ALGORITHM_FUZZY, "ạ", "aọ", "Decomposed diacritics, character mismatch");

	tap_plan();

	return EXIT_SUCCESS;
}
