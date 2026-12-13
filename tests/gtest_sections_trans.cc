#include "sections_trans.h"

#include <gtest/gtest.h>
#include <string>

using namespace testing;
using namespace std;

TEST(SectionsTransTest, trans_section_performance)
{
   // Look at the duration of this test for a rough performance indicator.
   {
      for (uint32_t i = 0; i < 1000000; i++)
      {
         string value = "non-free-firmware/admin";
         string expected = "System Administration (non-free-firmware)";
         string result = trans_section(value);
         EXPECT_EQ(result, expected);
      }
   }
}

TEST(SectionsTransTest, trans_section_values)
{
   // Test various variations of the sections string.
   // The expected results are as per the old implementation.

   {
      string value = "";
      string expected = "";
      EXPECT_EQ(trans_section(value), expected);
   }

   {
      string value = "-";
      string expected = "-";
      EXPECT_EQ(trans_section(value), expected);
   }

   {
      string value = "Unknown";
      string expected = "Unknown";
      EXPECT_EQ(trans_section(value), expected);
   }

   {
      string value = "admin";
      string expected = "System Administration";
      EXPECT_EQ(trans_section(value), expected);
   }

   {
      string value = "cli-mono";
      string expected = "Mono/CLI Infrastructure";
      EXPECT_EQ(trans_section(value), expected);
   }

   {
      string value = "contrib/admin";
      string expected = "System Administration (contrib)";
      EXPECT_EQ(trans_section(value), expected);
   }

   {
      string value = "non-free-firmware/admin";
      string expected = "System Administration (non-free-firmware)";
      EXPECT_EQ(trans_section(value), expected);
   }
}

#include "rsources.h"

TEST(RSourcesTest, listParserParse)
{
   {
      string input
      (
         "# Top-level comment line\n"
         "   # Indented comment line\n"
         "\n"
         "# Basic enabled deb entry with several sections\n"
         "deb http://archive.example.com/ubuntu jammy main restricted universe multiverse\n"
         "\n"
         "# Enabled deb-src entry\n"
         "deb-src http://archive.example.com/ubuntu jammy main\n"
         "\n"
         "# Disabled entry: a commented-out repository\n"
         "# deb http://disabled.example.com/ubuntu jammy main\n"
         "\n"
         "# Disabled deb-src with leading whitespace and no space after the hash\n"
         "    #deb-src http://disabled.example.com/ubuntu jammy main\n"
         "\n"
         "# Options block with a single option\n"
         "deb [arch=amd64] http://arch.example.com/debian bookworm main\n"
         "\n"
         "# Options block with comma-separated values and a path-valued option\n"
         "deb [arch=amd64,i386 signed-by=/usr/share/keyrings/example.gpg] http://multi.example.com/debian bookworm main\n"
         "\n"
         "# Options block with a space-separated option list\n"
         "deb [arch=amd64 trusted=yes] http://trusted.example.com/debian stable main\n"
         "\n"
         "# Quoted URI\n"
         "deb \"http://quoted.example.com/debian\" stable main\n"
         "\n"
         "# Tab-separated fields\n"
         "deb\thttp://tab.example.com/debian\tstable\tmain\n"
         "\n"
         "# Irregular runs of spaces\n"
         "deb   http://spaces.example.com/debian    stable    main\n"
         "\n"
         "# Trailing whitespace after the last section\n"
         "deb http://trailing.example.com/debian stable main   \n"
         "\n"
         "# Flat repository: distribution ends in \"/\", no sections\n"
         "deb http://flat.example.com/repo ./\n"
         "\n"
         "# Flat repository with an absolute \"/\" distribution and an options block\n"
         "deb [arch=amd64] http://flat.example.com/repo2 /\n"
         "\n"
         "# Inline comment after sections\n"
         "deb http://inline.example.com/debian stable main # trailing comment\n"
         "\n"
         "# Inline comment with no space after the hash\n"
         "deb http://inline2.example.com/debian stable main contrib #another comment\n"
         "\n"
         "# Whitespace-only line (treated as blank)\n"
         "   \n"
         "\n"
         "# Blank line directly after another blank line\n"
         "\n"
         "# Final valid entry\n"
         "deb http://last.example.com/debian stable main\n"
      );

      string version = RSources::ListParser::getVersion();
      EXPECT_EQ(version, "Test version");

      RSources::Document doc = RSources::ListParser::parse(input);
      string output = doc.write();
      EXPECT_EQ(input, output);
   }
}
