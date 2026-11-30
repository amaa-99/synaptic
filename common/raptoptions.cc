/* raptoptions.cc - configuration handling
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

#include "config.h" // IWYU pragma: associated

#include "raptoptions.h"

#include "i18n.h"
#include "rconfiguration.h"

#include <apt-pkg/error.h>
#include <apt-pkg/fileutl.h>
#include <apt-pkg/strutl.h>
#include <apt-pkg/tagfile.h>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

using namespace std;

RAPTOptions *_roptions = new RAPTOptions;

ostream &operator<<(ostream &os, const RAPTOptions::packageOptions &o)
{
   os << o.isNew;
   return os;
}

istream &operator>>(istream &is, RAPTOptions::packageOptions &o)
{
   is >> o.isNew;
   return is;
}

bool RAPTOptions::store() const
{
   ofstream out;
   if (!RPackageOptionsFile(out)) {
      return false;
   }

   for (packageOptionsIter it = _roptions->_packageOptions.begin(); it != _roptions->_packageOptions.end(); ++it) {
      // we only write out if it's new and the pkgname is not empty
      if (it->second.isNew && !it->first.empty()) {
         out << it->first << " " << it->second << '\n';
      }
   }

   out.close(); // Flush and close before returning, so that the error state can be checked.
   return static_cast<bool>(out);   // Return false in case an error occurred.
}

bool RAPTOptions::restore()
{
   ifstream in;
   if (!RPackageOptionsFile(in)) {
      return false;
   }

   string line;
   while (getline(in, line))
   {
      istringstream strstr(line);
      string pkg;
      packageOptions o;
      if (strstr >> pkg >> o) {
         _packageOptions[pkg] = o;
      }
   }

   if (in.bad()) {
      return false;
   }

   string oldFilename = RConfDir() + "/preferences";
   string newFilename = RStateDir() + "/preferences";

   // Upgrade code for older synaptic versions (can go away in the future).
   if (FileExists(oldFilename)) {
      rename(oldFilename.c_str(), newFilename.c_str());
   }

   if (!FileExists(newFilename)) {
      return true;
   }

   FileFd Fd(newFilename, FileFd::ReadOnly);
   pkgTagFile TF(&Fd);
   if (_error->PendingError() == true) {
      return false;
   }

   pkgTagSection Tags;
   while (TF.Step(Tags) == true)
   {
      string Name = Tags.FindS("Package");

      if (Name.empty() == true) {
         return _error->Error(_("Invalid record in the preferences file, no Package header"));
      }

      if (Name == "*") {
         Name.clear();
      }

      const char *Start;
      const char *End;
      if (Tags.Find("Pin", Start, End) == false) {
         continue;
      }

      const char *Word = Start;

      // Skip spaces.
      for (; Word != End && isspace(*Word) == 0; Word++);

      // Parse the type, we are only interesseted in "version" for now
      if (Name.empty() || (stringcasecmp(Start, Word, "version") != 0)) {
         continue;
      }

      // Skip spaces.
      for (; Word != End && isspace(*Word) != 0; Word++);

      setPackageLock(Name.c_str(), true);
   }

   // deborphan stuff
   rereadOrphaned();

   return true;
}

void RAPTOptions::rereadOrphaned()
{
   // forget about any previously orphaned packages
   for (packageOptionsIter it = _roptions->_packageOptions.begin();
        it != _roptions->_packageOptions.end();
        it++) {
      (*it).second.isOrphaned = false;
   }

   // mvo: call deborphan and read package list from it
   //      TODO: make deborphan a library to make this cleaner
   FILE *fp;
   char buf[255];
   char cmd[] = "/usr/bin/deborphan";
   // FIXME: fail silently if deborphan is not installed - change this?
   if (!FileExists(cmd))
      return;
   fp = popen(cmd, "r");
   if (fp == NULL) {
      // cerr << "deborphan failed" << endl;
      return;
   }
   while (fgets(buf, sizeof(buf), fp) != NULL) {
      // remove newline at end and strip architecture suffix
      buf[strcspn(buf, "\n:")] = '\0';
      // cout << "buf: " << buf << endl;
      setPackageOrphaned(buf, true);
   }
   pclose(fp);
}

bool RAPTOptions::getPackageOrphaned(const char *package)
{
   string tmp = string(package);

   if (_packageOptions.find(tmp) == _packageOptions.end())
      return false;

   // cout << "getPackageOrphaned("<<package<<") called"<<endl;
   return _packageOptions[tmp].isOrphaned;
}

void RAPTOptions::setPackageOrphaned(const char *package, bool flag)
{
   // cout << "orphaned called pkg: " << package << endl;
   _packageOptions[string(package)].isOrphaned = flag;
}

bool RAPTOptions::getPackageLock(const char *package)
{
   string tmp = string(package);

   if (_packageOptions.find(tmp) == _packageOptions.end())
      return false;

   return _packageOptions[tmp].isLocked;
}

void RAPTOptions::setPackageLock(const char *package, bool lock)
{
   _packageOptions[string(package)].isLocked = lock;
}

bool RAPTOptions::getPackageNew(const char *package)
{
   string tmp = string(package);

   if (_packageOptions.find(tmp) == _packageOptions.end())
      return false;

   return _packageOptions[tmp].isNew;
}

void RAPTOptions::setPackageNew(const char *package, bool lock)
{
   _packageOptions[string(package)].isNew = lock;
}

void RAPTOptions::forgetNewPackages()
{
   for (packageOptionsIter it = _roptions->_packageOptions.begin();
        it != _roptions->_packageOptions.end();
        it++) {
      (*it).second.isNew = false;
   }
}
