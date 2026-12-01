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
