/* sections_trans.cc - translate debian sections into friendlier names
 *  (c) 2004 Michael Vogt
 *
 */

#include "config.h" // IWYU pragma: associated

#include "sections_trans.h"

#include "i18n.h"

#include <algorithm>
#include <apt-pkg/strutl.h>
#include <format>
#include <string>
#include <string_view>

using namespace std;

string trans_section(string_view sec)
{
   // https://www.debian.org/doc/debian-policy/ch-archive.html#sections
   // The Section field should be of the form:
   // - section if the package is in the main archive area,
   // - area/section if the package is in the non-free-firmware, contrib or non-free archive areas.

   struct Section
   {
      string_view name;    // As defined in the package's section filed of the control file.
      string_view value;   // The corresponding translated text to be shown in the UI.
   };

   static const array sections = []()
   {
      // The Debian archive maintainers provide the authoritative list of sections.
      // https://www.debian.org/doc/debian-policy/ch-archive.html#sections

      array sections_ =
      {
         // TRANSLATORS: Alias for the Debian package section "admin"
         Section{"admin", _("System Administration")},
         // TRANSLATORS: Alias for the Debian package section "base"
         Section{"base", _("Base System")},
         // TRANSLATORS: Alias for the Debian package section "cli-mono"
         Section{"cli-mono", _("Mono/CLI Infrastructure")},
         // TRANSLATORS: Alias for the Debian package section "comm"
         Section{"comm", _("Communication")},
         // TRANSLATORS: Alias for the Debian package section "database"
         Section{"database", _("Databases")},
         // TRANSLATORS: Alias for the Debian package section "devel"
         Section{"devel", _("Development")},
         // TRANSLATORS: Alias for the Debian package section "doc"
         Section{"doc", _("Documentation")},
         // TRANSLATORS: Alias for the Debian package section "debug"
         Section{"debug", _("Debug")},
         // TRANSLATORS: Alias for the Debian package section "editors"
         Section{"editors", _("Editors")},
         // TRANSLATORS: Alias for the Debian package section "electronics"
         Section{"electronics", _("Electronics")},
         // TRANSLATORS: Alias for the Debian package section "embedded"
         Section{"embedded", _("Embedded Devices")},
         // TRANSLATORS: Alias for the Debian package section "fonts"
         Section{"fonts", _("Fonts")},
         // TRANSLATORS: Alias for the Debian package section "games"
         Section{"games", _("Games and Amusement")},
         // TRANSLATORS: Alias for the Debian package section "gnome"
         Section{"gnome", _("GNOME Desktop Environment")},
         // TRANSLATORS: Alias for the Debian package section "graphics"
         Section{"graphics", _("Graphics")},
         // TRANSLATORS: Alias for the Debian package section "gnu-r"
         Section{"gnu-r", _("GNU R statistical system")},
         // TRANSLATORS: Alias for the Debian package section "gnustep"
         Section{"gnustep", _("Gnustep Desktop Environment")},
         // TRANSLATORS: Alias for the Debian package section "golang"
         Section{"golang", _("Go Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "hamradio"
         Section{"hamradio", _("Amateur Radio")},
         // TRANSLATORS: Alias for the Debian package section "haskell"
         Section{"haskell", _("Haskell Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "httpd"
         Section{"httpd", _("Web servers")},
         // TRANSLATORS: Alias for the Debian package section "interpreters"
         Section{"interpreters", _("Interpreted Computer Languages")},
         // TRANSLATORS: Alias for the Debian package section "java"
         Section{"java", _("Java Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "javascript"
         Section{"javascript", _("JavaScript Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "KDE"
         Section{"kde", _("KDE Desktop Environment")},
         // TRANSLATORS: Alias for the Debian package section "kernel"
         Section{"kernel", _("Kernel and modules")},
         // TRANSLATORS: Alias for the Debian package section "libdevel"
         Section{"libdevel", _("Libraries - Development")},
         // TRANSLATORS: Alias for the Debian package section "libs"
         Section{"libs", _("Libraries")},
         // TRANSLATORS: Alias for the Debian package section "lisp"
         Section{"lisp", _("Lisp Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "localization"
         Section{"localization", _("Localization")},
         // TRANSLATORS: Alias for the Debian package section "mail"
         Section{"mail", _("Email")},
         // TRANSLATORS: Alias for the Debian package section "math"
         Section{"math", _("Mathematics")},
         // TRANSLATORS: Alias for the Debian package section "misc"
         Section{"misc", _("Miscellaneous - Text Based")},
         // TRANSLATORS: Alias for the Debian package section "net"
         Section{"net", _("Networking")},
         // TRANSLATORS: Alias for the Debian package section "news"
         Section{"news", _("Newsgroup")},
         // TRANSLATORS: Alias for the Debian package section "ocaml"
         Section{"ocaml", _("OCaml Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "oldlibs"
         Section{"oldlibs", _("Libraries - Old")},
         // TRANSLATORS: Alias for the Debian package section "otherosfs"
         Section{"otherosfs", _("Cross Platform")},
         // TRANSLATORS: Alias for the Debian package section "perl"
         Section{"perl", _("Perl Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "php"
         Section{"php", _("PHP Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "python"
         Section{"python", _("Python Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "ruby"
         Section{"ruby", _("Ruby Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "rust"
         Section{"rust", _("Rust Programming Language")},
         // TRANSLATORS: Alias for the Debian package section "science"
         Section{"science", _("Science")},
         // TRANSLATORS: Alias for the Debian package section "shells"
         Section{"shells", _("Shells")},
         // TRANSLATORS: Alias for the Debian package section "sound"
         Section{"sound", _("Multimedia")},
         // TRANSLATORS: Alias for the Debian package section "task"
         Section{"tasks", _("Tasks")},
         // TRANSLATORS: Alias for the Debian package section "tex"
         Section{"tex", _("TeX Authoring")},
         // TRANSLATORS: Alias for the Debian package section "text"
         Section{"text", _("Word Processing")},
         // TRANSLATORS: Alias for the Debian package section "utils"
         Section{"utils", _("Utilities")},
         // TRANSLATORS: Alias for the Debian package section "vcs"
         Section{"vcs", _("Version Control Systems")},
         // TRANSLATORS: Alias for the Debian package section "video"
         Section{"video", _("Video software")},
         // TRANSLATORS: Alias for the Debian package section "web"
         Section{"web", _("World Wide Web")},
         // TRANSLATORS: Alias for the Debian package section "x11"
         Section{"x11", _("Miscellaneous - Graphical")},
         // TRANSLATORS: Alias for the Debian package section "xfce"
         Section{"xfce", _("Xfce Desktop Environment")},
         // TRANSLATORS: Alias for the Debian package section "zope"
         Section{"zope", _("Zope/Plone Environment")},
         // TRANSLATORS: The section of the package is not known
         Section{"unknown", _("Unknown")},
         // TRANSLATORS: Alias for the Debian package section "alien"
         Section{"alien", _("Converted From RPM by Alien")},
         // TRANSLATORS: Ubuntu translations section
         Section{"translations", _("Internationalization and localization")},
         // TRANSLATORS: metapackages section
         Section{"metapackages", _("Meta Packages")},
         // TRANSLATORS: Alias for the Debian package section "education"
         Section{"education", _("Education")},
         // TRANSLATORS: Alias for the Debian package section "introspection"
         Section{"introspection", _("GObject Introspection data")},
         // TRANSLATORS: Alias for the Debian package section "non free"
         Section{"non-free", _("non free")},
         // TRANSLATORS: Alias for the Debian package section "contrib"
         //              Free software that depends on non-free software
         Section{"contrib", _("contrib")},
      };

      // The array neeeds to get sorted for the search using std::lower_bound to work correctly.

      sort(sections_.begin(), sections_.end(), [](const Section &left, const Section &right)
      {
         return left.name < right.name;
      });

      return sections_; // Return the sorted array to be stored in 'sections'.
   }();

   auto translate = [](string_view name) -> string_view
   {
      const Section *it = lower_bound(sections.begin(), sections.end(), name, [](const Section &section, string_view name)
      {
         return section.name < name;
      });

      if ((it != sections.end()) && (it->name == name))
      {
         return it->value;
      }

      return name;
   };

   string_view suffix;

   if (string::size_type n = sec.find('/'); n != string::npos)
   {
      suffix = translate(sec.substr(0, n));
      sec.remove_prefix(n + 1);
   }

   string_view translated = translate(sec);

   if (!suffix.empty())
   {
      return format("{} ({})", translated, suffix);
   }

   return string(translated);
}
