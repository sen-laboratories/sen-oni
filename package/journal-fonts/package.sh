#!/bin/sh
# SPDX-License-Identifier: MIT
# SPDX-FileCopyrightText: 2026 SEN Labs e.U.
#
# Makes the optional package journal_fonts: free fonts for the text of journal entries (the styles of the templates name them; the settings of the journal offer them first).
#   sh package.sh <folder with the downloaded font families>
# The fonts are not kept in this repository. Only static fonts (app_server cannot draw variable ones), of each family the regular, italic, bold and bold italic,
# and its licence (all under the SIL Open Font License 1.1). REVISION overrides the revision (default 1). Run on Haiku.
set -e
here=$(cd "$(dirname "$0")" && pwd)
source=$1
[ -d "$source" ] || { echo "usage: sh package.sh <folder with the font families>" >&2; exit 1; }
VERSION=1.0-${REVISION:-1}
stage=$here/stage
fonts=$stage/data/fonts/ttfonts
docs=$stage/documentation/packages/journal_fonts
rm -rf "$stage"
mkdir -p "$fonts" "$docs"

# <folder of the family> <name of its files>
while read -r folder name; do
	dir=$(find "$source" -type d -name "$folder" | head -n1)
	[ -n "$dir" ] && [ -f "$dir/OFL.txt" ] || { echo "$folder: not found, or without its licence (OFL.txt)" >&2; exit 1; }
	found=0
	for style in Regular Italic Bold BoldItalic; do
		file=$(find "$dir" -type f \( -name "$name-$style.ttf" -o -name "$name-$style.otf" \) | head -n1)
		[ -n "$file" ] || continue
		cp "$file" "$fonts/"
		found=1
	done
	[ $found = 1 ] || { echo "$folder: no font files $name-*" >&2; exit 1; }
	cp "$dir/OFL.txt" "$docs/OFL-$folder.txt"
done <<'FAMILIES'
Architects_Daughter ArchitectsDaughter
Atkinson_Hyperlegible AtkinsonHyperlegible
Atkinson_Hyperlegible_Next AtkinsonHyperlegibleNext
Clarity_City ClarityCity
Cormorant Cormorant
Courier_Prime CourierPrime
IBM_Plex_Sans IBMPlexSans
Inter Inter_18pt
Lekton Lekton
Patrick_Hand PatrickHand
FAMILIES

cat > "$stage/.PackageInfo" <<INFO
name			journal_fonts
version			$VERSION
architecture		any
summary			"Fonts for the journal of SEN"
description		"Free typewriter, handwriting and sans serif fonts for the text of journal entries: Courier Prime, Patrick Hand, Architects Daughter, IBM Plex Sans, Inter, Atkinson Hyperlegible, Clarity City, Cormorant and Lekton."
packager		"$(sed -n 's/^packager[[:space:]]*"\(.*\)"/\1/p' "$here/../PackageInfo.oni.in")"
vendor			"SEN Labs e.U."
licenses		{ "SIL Open Font License v1.1" }
copyrights		{ "The authors of the fonts (see their licences)" }
provides		{ journal_fonts = $VERSION }
urls			{ "https://github.com/sen-laboratories/sen-oni" }
INFO

out=$here/journal_fonts-$VERSION-any.hpkg
rm -f "$here"/journal_fonts-*.hpkg
package create -C "$stage" "$out" >/dev/null
rm -rf "$stage"
echo "created $out"
