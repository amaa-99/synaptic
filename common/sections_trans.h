/* Translation table for debian sections
 * (c) 2004 Michael Vogt
 */

#pragma once

#include "config.h" // IWYU pragma: associated

#include <string>
#include <string_view>

std::string trans_section(std::string_view sec);
