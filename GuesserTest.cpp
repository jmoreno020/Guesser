/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Guesser.h"

class GuesserTest : public ::testing::Test
{
	protected:
		GuesserTest(){} //constructor runs before each test
		virtual ~GuesserTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// Example "smoke test" (can be deleted)
TEST(GuesserTest, smoke_test)
{
  Guesser object("Secret");
  ASSERT_EQ( 1+1, 2 );
}

//added comment for push github practice
//=========================================
// truncation boundary tests
//========================================= 

TEST(GuesserTest, max_chars_not_truncated) {
  //initialize a string thats 32 chars
  std::string exact32 = "12345678901234567890123456789012";
  //set the secret to this string
  Guesser object(exact32);
  //match check against the same string, should match.
  ASSERT_TRUE(object.match(exact32));
}

TEST(GuesserTest, max_distance_from_guess) {
  //initialize a string of 32 chars
  std::string exact32 = "12345678901234567890123456789012";
  //set the secret to the string
  Guesser object(exact32);
  //geuss empty and check against the full length
  ASSERT_EQ(object.distance(""), 32);
}

TEST(GuesserTest, truncate_over_max) {
  //initialize chars above 32 limit 
  std::string over35 = "12345678901234567890123456789012345";
  //find the truncated version
  std::string first32 = "12345678901234567890123456789012";
  //set the secret to truncated version
  Guesser object(over35);
  //make sure they match and the over limit is truncated
  ASSERT_TRUE(object.match(first32));
}

TEST(GuesserTest, truncated_distance_verify) {
  //initialize chars above
  std::string over35 = "12345678901234567890123456789012345";
  //set it to the secret
  Guesser object(over35);
  //distance from empty should still be 32
  ASSERT_EQ(object.distance(""), 32);
}

TEST(GuesserTest, difference_with_guess_over) {
  std::string over35 = "12345678901234567890123456789012345";
  Guesser object(over35);
  //ensure that a guess over the truncated amount is that many characters "off" from the guess
  ASSERT_EQ(object.distance(over35), 3);
}

TEST(GuesserTest, over_32_input_match) {
  std::string over35 = "12345678901234567890123456789012345";
  Guesser object(over35);
  //ensure an input over the max does not match the truncated secret
  ASSERT_FALSE(object.match(over35));
}

TEST(GuesserTest, empty_input_match) {
  Guesser object("");
  ASSERT_TRUE(object.match(""));
}

// ==========================================
// distance() Circumstances
// ==========================================

TEST(GuesserTest, matched_string_distance) {
  Guesser object("apple");
  ASSERT_EQ(object.distance("apple"), 0);
}

TEST(GuesserTest, one_char_off) {
  Guesser object("apple");
  ASSERT_EQ(object.distance("apply"), 1);
}

TEST(GuesserTest, same_quant_diff_chars) {
  Guesser object("abc");
  ASSERT_EQ(object.distance("xyz"), 3);
}

TEST(GuesserTest, case_sensitive_diff) {
  Guesser object("Apple");
  ASSERT_EQ(object.distance("apple"), 1);
}

TEST(GuesserTest, shorter_than_secret_diff) {
  Guesser object("apple");
  ASSERT_EQ(object.distance("app"), 2);
}

TEST(GuesserTest, longer_than_secret_diff) {
  Guesser object("apple");
  ASSERT_EQ(object.distance("apples"), 1);
}

TEST(GuesserTest, way_longer_than_secret_diff) {
  Guesser object("apple");
  ASSERT_EQ(object.distance("applesauce_extra_long"), 5);
}

TEST(GuesserTest, empty_secret_nonempty_guess) {
  Guesser object("");
  ASSERT_EQ(object.distance("anything"), 0);
}

// ==========================================
// match() & Locking Circumstances
// ==========================================

TEST(GuesserTest, wrong_guess_false) {
  Guesser object("apple");
  ASSERT_FALSE(object.match("apply"));
}

TEST(GuesserTest, test_distance_one) {
  Guesser object("apple");
  object.match("apply");
  ASSERT_TRUE(object.match("apple"));
}

TEST(GuesserTest, test_distance_two) {
  Guesser object("apple");
  object.match("app");
  ASSERT_TRUE(object.match("apple"));
}

TEST(GuesserTest, test_distance_three_lock) {
  Guesser object("apple");
  object.match("ap");//guess 1
  ASSERT_FALSE(object.match("apple"));//guess 2, correct
}

TEST(GuesserTest, wrong_then_right) {
  Guesser object("apple");
  object.match("apply");//guess 1
  object.match("applz");//guess 2
  ASSERT_TRUE(object.match("apple"));//guess 3, correct
}

TEST(GuesserTest, three_wrong_lock_out) {
  Guesser object("apple");
  object.match("apply");//guess 1
  object.match("applz");//guess 2
  object.match("applx");//guess 3
  ASSERT_FALSE(object.match("apple"));//geuss 4, is correct but locked out
}

TEST(GuesserTest, match_guess_reset) {
  Guesser object("apple");
  object.match("apply"); // 1st wrong
  object.match("applz"); // 2nd wrong
  object.match("apple"); // true match -> resets remaining to 3
  object.match("apply"); // 1st wrong after reset
  object.match("applz"); // 2nd wrong after reset
  ASSERT_TRUE(object.match("apple")); // should succeed on 3rd attempt
}
