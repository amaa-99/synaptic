/* raptoptions.h - configuration handling
 *
 * Copyright (c) 2000, 2001 Conectiva S/A
 *
 * Author: Alfredo K. Kojima <kojima@conectiva.com.br>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307
 * USA
 */

#pragma once

#include "config.h" // IWYU pragma: associated

#include <map>
#include <iostream>
#include <string>

class RAPTOptions;

extern RAPTOptions *_roptions;

class RAPTOptions
{
 public:

   struct packageOptions
   {
      bool isLocked = false;
      bool isOrphaned = false;
      bool isNew = false;
   };

   bool store() const;
   bool restore();

   bool getPackageLock(const char *package) const
   {
      const auto it = _packageOptions.find(package);
      return (it != _packageOptions.end()) && it->second.isLocked;
   }

   void setPackageLock(const char *package, bool lock)
   {
      _packageOptions[package].isLocked = lock;
   }

   bool getPackageOrphaned(const char *package) const
   {
      const auto it = _packageOptions.find(package);
      return (it != _packageOptions.end()) && it->second.isOrphaned;
   }

   void setPackageOrphaned(const char *package, bool flag = true)
   {
      _packageOptions[package].isOrphaned = flag;
   }

   void rereadOrphaned();

   bool getPackageNew(const char *package) const
   {
      const auto it = _packageOptions.find(package);
      return (it != _packageOptions.end()) && it->second.isNew;
   }

   void setPackageNew(const char *package, bool flag = true)
   {
      _packageOptions[package].isNew = flag;
   }

   void forgetNewPackages()
   {
      for (packageOptionsIter it = _roptions->_packageOptions.begin(); it != _roptions->_packageOptions.end(); ++it) {
         it->second.isNew = false;
      }
   }

 private:

   using packageOptionsIter = std::map<std::string, RAPTOptions::packageOptions>::iterator;
   std::map<std::string, packageOptions> _packageOptions;
};

std::ostream &operator<<(std::ostream &os, const RAPTOptions::packageOptions &);
std::istream &operator>>(std::istream &is, RAPTOptions::packageOptions &o);
