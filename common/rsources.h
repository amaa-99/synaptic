/* rsource.h - access the sources.list file
 *
 * Copyright (c) 1999 Patrick Cole <z@amused.net>
 *           (c) 2002 Synaptic development team
 *
 * Author: Patrick Cole <z@amused.net>
 *         Michael Vogt <mvo@debian.org>
 *         Gustavo Niemeyer <niemeyer@conectiva.com>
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

#include <iostream>
#include <list>
#include <string>

class SourcesList
{
 public:
   enum RecType {
      Deb = 1 << 0,
      DebSrc = 1 << 1,
      Disabled = 1 << 4,
      Comment = 1 << 5,
   };

   // record the type because deb822 is read-only for now
   // (until we can fully represent it)
   enum FileFormat { OneLine, Deb822 };

   struct SourceRecord
   {
      unsigned int Type;
      std::string VendorID;
      std::string URI;
      std::string Dist;
      std::string *Sections;
      unsigned short NumSections;
      std::string Comment;
      std::string SourceFile;
      FileFormat Format;

      bool SetType(std::string);
      std::string GetType() const;
      // For display: "deb deb-src" when a stanza declares both types
      std::string TypeLabel() const;
      bool SetURI(std::string);

      SourceRecord() : Type(0), Sections(0), NumSections(0), Format(OneLine)
      {}
      ~SourceRecord()
      {
         if (Sections)
            delete[] Sections;
      }
      SourceRecord &operator=(const SourceRecord &);
   };

   std::list<SourceRecord *> SourceRecords;

 private:
   SourceRecord *AddSourceNode(SourceRecord &);

 public:
   SourceRecord *AddEmptySource();
   void RemoveSource(SourceRecord *&);
   void SwapSources(SourceRecord *&, SourceRecord *&);
   bool ReadSourcePart(std::string listpath);
   bool ReadDeb822SourcePart(std::string path);
   bool ReadSourceDir(std::string Dir);
   bool ReadSources();
   bool UpdateSources();

   SourcesList() {}
   ~SourcesList();
};

std::ostream &operator<<(std::ostream &, const SourcesList::SourceRecord &);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

#include <string>
#include <vector>
#include <string_view>
#include <memory>
#include <iostream>
#include <sstream>

namespace RSources
{
   struct TextSpan
   {
      size_t begin;
      size_t end;
   };

   class SourceNode
   {
    public:

      virtual ~SourceNode() = default;
      virtual void serialize(std::ostream& os) const = 0;

      TextSpan rawSpan;
      std::string rawText;
   };

   class PassiveNode : public SourceNode
   {
    public:

      void serialize(std::ostream& os) const override
      {
         os << rawText;
      }
   };

   class SourceEntry : public SourceNode
   {
    public:

      std::string type;
      std::string options;
      std::string uri;
      std::string suite;
      std::string components;
      std::string trailingText;
      bool dirty = false;

      void serialize(std::ostream& os) const override;
   };

   class Deb822Stanza : public SourceNode
   {
    public:

      struct Field
      {
         std::string key;
         std::string value;
      };

      std::vector<Field> fields;
      bool dirty = false;

      void serialize(std::ostream& os) const override;
   };

   class Document
   {
    public:

      std::vector<std::unique_ptr<SourceNode>> nodes;

      void write(std::ostream& os) const
      {
         for (const std::unique_ptr<SourceNode> &node : nodes)
         {
            node->serialize(os);
         }
      }

      std::string write() const
      {
         std::ostringstream oss;
         write(oss);
         return oss.str();
      }
   };

   class BaseParser
   {
    public:

      static bool isPassive(std::string_view line)
      {
         std::string_view trimmed = trimLeft(line);
         return trimmed.empty() || trimmed.starts_with('#');
      }

      static std::string_view trimLeft(std::string_view sv)
      {
         while (!sv.empty() && isspace(static_cast<unsigned char>(sv.front()))) sv.remove_prefix(1);
         return sv;
      }

      static std::string_view trimRight(std::string_view sv)
      {
         while (!sv.empty() && isspace(static_cast<unsigned char>(sv.back()))) sv.remove_suffix(1);
         return sv;
      }

      static std::string readStream(std::istream& input)
      {
         return std::string((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
      }
   };

   class ListParser
   {
    public:

      static std::string getVersion()
      {
         return "Test version.";
      }

      static Document parse(std::istream& input)
      {
         return parse(BaseParser::readStream(input));
      }

      static Document parse(std::string_view content);

    private:

      static std::unique_ptr<SourceNode> parseSourceLine(std::string_view line, std::string_view fullLine, size_t start, size_t end);
   };

   class Deb822Parser
   {
    public:

      static Document parse(std::istream& input)
      {
         return parse(BaseParser::readStream(input));
      }

      static Document parse(std::string_view content);
   };
}
