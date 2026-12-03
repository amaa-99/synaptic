/* rpackage.h - wrapper for accessing package information
 *
 * Copyright (c) 2000, 2001 Conectiva S/A
 *               2002 Michael Vogt <mvo@debian.org>
 *
 * Author: Alfredo K. Kojima <kojima@conectiva.com.br>
 *         Michael Vogt <mvo@debian.org>
 *
 * Portions Taken from Gnome APT
 *   Copyright (C) 1998 Havoc Pennington <hp@pobox.com>
 *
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

#include "i18n.h"

#include <apt-pkg/depcache.h>
#include <apt-pkg/pkgcache.h>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

class RPackageLister;
class pkgAcquire;
class pkgRecords;

// taken from apt (pkgcache.cc) to make our life easier
// (and added "RDepends" as last element)
static const char *DepTypeStr[] = {
   "",
   _("Depends"),
   _("PreDepends"),
   _("Suggests"),
   _("Recommends"),
   _("Conflicts"),
   _("Replaces"),
   _("Obsoletes"),
   _("Breaks"),
   _("Enhances"),
   /* padding */
   "",
   "",
   "",
   "",
   "",
   // make sure this is always the last member
   _("Dependency of"),
};

typedef struct
{
   pkgCache::Dep::DepType type; // type as enum
   const char *name;            // target pkg name
   const char *version;         // target version
   const char *versionComp;     // target version compare type ( << , > etc)
   bool isSatisfied;            // dependecy is satified
   bool isVirtual;              // package is virtual
   bool isOr;                   // or dependency (with next pkg)
} DepInformation;


class RPackage
{
 public:

   RPackageLister *const _lister;

 protected:

   #ifdef WITH_APT_MULTIARCH_SUPPORT
      std::string fullname;
   #endif
   pkgDepCache *const _depcache;
   pkgRecords *const _records;
   std::unique_ptr<pkgCache::PkgIterator> _package;

   // save the default candidate version to undo version selection
   std::string _defaultCandVer;

   bool _notify;
   int _boolFlags;

 public:

   enum Flags {
      FKeep = 1 << 0,
      FInstall = 1 << 1,
      FNewInstall = 1 << 2,
      FReInstall = 1 << 3,
      FUpgrade = 1 << 4,
      FDowngrade = 1 << 5,
      FRemove = 1 << 6,
      FHeld = 1 << 7,
      FInstalled = 1 << 8,
      FOutdated = 1 << 9,
      FNowBroken = 1 << 10,
      FInstBroken = 1 << 11,
      FOrphaned = 1 << 12,
      FPinned = 1 << 13,
      FNew = 1 << 14,
      FResidualConfig = 1 << 15,
      FNotInstallable = 1 << 16,
      FPurge = 1 << 17,
      FImportant = 1 << 18,
      FOverrideVersion = 1 << 19,
      FIsAuto = 1 << 20,
      FIsGarbage = 1 << 21,
      FNowPolicyBroken = 1 << 22,
      FInstPolicyBroken = 1 << 23,
   };

   enum UpdateImportance { IUnknown, INormal, ICritical, ISecurity };

   pkgCache::PkgIterator *package() const
   {
      return _package.get();
   }

   const char *name() const
   {
      #ifdef WITH_APT_MULTIARCH_SUPPORT
         return fullname.c_str();
      #else
         const char *s = _package->Name();
         return (s != NULL) ? s : "";
      #endif
   }

   std::string section() const;
   std::string priority() const;

   std::string summary() const;
   std::string description() const;

   std::string installedFiles() const;
   std::string arch() const;

   // package is also available for the native architecture
   // (note that packages installed are never considered a duplicate
   bool isMultiArchDuplicate() const;

   // get changelog file from the debian server
   std::string getChangelogFile(pkgAcquire *fetcher) const;
   // get screenshot file from the debian server
   std::string getScreenshotFile(pkgAcquire *fetcher, bool thumb = true) const;

   std::vector<std::string> provides() const;

   // get all available versions (version, release)
   std::vector<std::pair<std::string, std::string>> getAvailableVersions() const;

   // get origins url of the package (e.g. http://security.ubuntu.com)
   std::vector<std::string> getCandidateOriginSiteUrls() const;
   // get origin "archive" release header (e.g. karmic, karmic-updates)
   std::vector<std::string> getCandidateOriginSuites() const;
   // get origin "origin" release header (e.g. Ubuntu,
   std::string getCandidateOriginStr() const;

   // get installed component (like main, contrib, non-free)
   std::string component() const;

   // get label of download site
   std::string label() const;

   // get origin (Origin tag from the release file)
   std::string origin() const;

   std::string maintainer() const;
   std::string homepage() const;

   const char *installedVersion() const;
   long installedSize() const;

   // sourcepkg
   std::string srcPackage() const;

   // relative to version that would be installed
   const char *availableVersion() const;
   pkgCache::VerIterator availableVersionIter() const;
   long availableInstalledSize() const;
   long availablePackageSize() const;

   // does the pkg depends on this one?
   bool dependsOn(const char *pkgname) const;

   // getDeps of installed pkg
   std::vector<DepInformation> enumDeps(bool useCanidateVersion = false) const;

   // reverse dependencies
   std::vector<DepInformation> enumRDeps() const;

   int getFlags() const;

   bool isInstall() const
   {
      return (*_depcache)[*_package].Install();
   }

   bool isInstalled() const
   {
      return !_package->CurrentVer().end();
   }

   bool isPinned() const
   {
      return ((_boolFlags & FPinned) != 0);
   }

   void setPinned(bool pinned)
   {
      _boolFlags = pinned ? (_boolFlags | FPinned) : (_boolFlags & ~FPinned);
   }

   bool wouldBreak() const;

   bool isTrusted() const;

   void setKeep();
   void setInstall();
   void setReInstall(bool flag);
   void setRemove(bool purge = false);

   void setNew(bool flag = true)
   {
      _boolFlags = flag ? (_boolFlags | FNew) : (_boolFlags & ~FNew);
   }

   void setOrphaned(bool flag = true)
   {
      _boolFlags = flag ? (_boolFlags | FOrphaned) : (_boolFlags & ~FOrphaned);
   }

   // set/unset the auto-installed flag
   void setAuto(bool flag = true)
   {
      _depcache->MarkAuto(*_package, flag);
   }

   void setNotify(bool flag = true)
   {
      _notify = flag;
   }

   void setRemoveWithDeps(bool purge = false);

   // mainpulate the candiate version
   bool setVersion(std::string verTag);
   void unsetVersion();
   std::string showWhyInstBroken();

   // Custom sort comparator to be used with std::sort.
   inline static bool byNameAscending(const RPackage *a, const RPackage *b)
   {
      return strcmp(a->name(), b->name()) < 0;
   };

   RPackage(RPackageLister *lister, pkgDepCache *depcache, pkgRecords *records, pkgCache::PkgIterator &pkg)
      : _lister(lister), _depcache(depcache), _records(records), _package(std::make_unique<pkgCache::PkgIterator>(pkg)), _notify(true), _boolFlags(0)
   {
      #ifdef WITH_APT_MULTIARCH_SUPPORT
         fullname = _package->FullName(true);
      #endif

      const pkgDepCache::StateCache &State = (*_depcache)[*_package];

      if (State.CandVersion != NULL)
      {
         _defaultCandVer = State.CandVersion;
      }
   }

   ~RPackage() = default;

 private:

   std::string getChangelogURI();

   static std::string parseDescription(const std::string &descr);

   // Expose these to the gtest unit tests:
   friend class RPackageTest_parseDescription_Test;
};
