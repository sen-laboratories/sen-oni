#!/bin/sh
# SPDX-License-Identifier: MIT
# SPDX-FileCopyrightText: 2026 SEN Labs e.U.
#
# Builds the HPKGs of SEN Ontology Native Interface: sen_oni (the installer, bin/mime as sen_mime and scripts/oni.sh as sen_oni) and
# one package sen_ontology_<name> for each ontology (its MIME types as compiled resources in data/sen/ontologies/<name>).
# Run make first (on Haiku). The packages are written to the repository root; set REVISION to override the revision (default 1).
set -e
cd "$(dirname "$0")"

[ -f bin/mime ] || { echo "bin/mime not found, run make first" >&2; exit 1; }
ARCH=$(getarch)
REVISION=${REVISION:-1}
# (SEN_VERSION_SUFFIX replaces dev for a preview; the ontologies have their own versions and ONTOLOGY_REVISION, which is REVISION if not set)
ONI_VERSION=1.0.0~${SEN_VERSION_SUFFIX:-dev}
ONTOLOGY_REVISION=${ONTOLOGY_REVISION:-$REVISION}
STAGE=package-build
OUT=$(pwd)

rm -rf $STAGE

# --- the installer
mkdir -p $STAGE/oni/bin $STAGE/oni/data/sen_oni $STAGE/oni/documentation/packages/sen_oni
cp -a assets/images/oni.png $STAGE/oni/data/sen_oni/oni.png
cp -a bin/mime $STAGE/oni/bin/sen_mime
cp -a scripts/oni.sh $STAGE/oni/bin/sen_oni
chmod 755 $STAGE/oni/bin/sen_oni
cp -a README.md LICENSE $STAGE/oni/documentation/packages/sen_oni/
sed -e "s|@VERSION@|$ONI_VERSION-$REVISION|g" -e "s|@ARCH@|$ARCH|g" package/PackageInfo.oni.in > $STAGE/oni/.PackageInfo
rm -f sen_oni-*.hpkg
package create -C $STAGE/oni "sen_oni-$ONI_VERSION-$REVISION-$ARCH.hpkg"
echo "created sen_oni-$ONI_VERSION-$REVISION-$ARCH.hpkg"

# --- the ontologies (the test ontology is not packaged)
resource_value()
{
	# $1: rdef file, $2: name of the string resource
	sed -n "s/^resource([0-9]*, \"$2\") \"\(.*\)\";\$/\1/p" "$1" | head -n1
}

rm -f sen_ontology_*.hpkg
for folder in ontologies/*/; do
	name=$(basename "$folder")
	[ "$name" = test ] && continue
	rdef="$folder/ontology.rdef"
	[ -f "$rdef" ] || continue

	version=$(resource_value "$rdef" SEN:onto:version)
	# (package/ontology-revisions: the revision of a package that changed alone, never lower than the general one)
	revision=$ONTOLOGY_REVISION
	listed=$(awk -v n="$name" '$1 == n { print $2 }' package/ontology-revisions 2>/dev/null | head -n1)
	[ -n "$listed" ] && [ "$listed" -gt "$revision" ] && revision=$listed
	description=$(resource_value "$rdef" SEN:onto:description | sed 's/"/\\"/g')
	summary="SEN ontology: $name"
	requires=
	[ "$name" = core ] || requires="	sen_ontology_core"

	target=$STAGE/$name/data/sen/ontologies/$name
	mkdir -p "$target" $STAGE/$name/documentation/packages/sen_ontology_$name
	# the types as compiled resources, in the same folders (entity/, relation/,...) as in the source
	find "$folder" -name '*.rdef' | while read -r file; do
		rel=${file#$folder}
		mkdir -p "$target/$(dirname "$rel")"
		rc -o "$target/${rel%.rdef}.rsrc" "$file"
	done
	# the templates that an ontology brings for its files (templates/*.md)
	if [ -d "${folder}templates" ]; then
		mkdir -p "$target/templates"
		for template in "${folder}"templates/*.md; do
			cp "$template" "$target/templates/"
			addattr -t mime BEOS:TYPE text/markdown "$target/templates/$(basename "$template")"
		done
	fi
	# pictures that programs lay over or beside the objects of the ontology (the stamp of a retracted work: Shoji); the drawings are in the source only
	for picture in "$folder"images/*.png; do
		[ -f "$picture" ] || continue
		mkdir -p "$target/images"
		cp "$picture" "$target/images/"
	done
	[ -f "$folder/README.md" ] && cp "$folder/README.md" $STAGE/$name/documentation/packages/sen_ontology_$name/
	# the notices and licenses of works of others that the ontology contains (icons): <name>.COPYING
	cp "$folder"/*.COPYING $STAGE/$name/documentation/packages/sen_ontology_$name/ 2>/dev/null || true
	copyrights="	\"2024-2026 SEN Labs e.U.\""
	licenses="	\"MIT\""
	if [ "$name" = temporal ]; then
		copyrights="$copyrights
	\"Calendar icon: Matthew McClintock\""
		licenses="$licenses
	\"Design Science License\""
	fi
	cp LICENSE $STAGE/$name/documentation/packages/sen_ontology_$name/

	sed -e "s|@NAME@|$name|g" -e "s|@VERSION@|$version-$revision|g" -e "s|@SUMMARY@|$summary|g" \
		-e "s|@DESCRIPTION@|$description|g" -e "s|@REQUIRES@|$requires|" package/PackageInfo.ontology.in \
		| COPYRIGHTS="$copyrights" LICENSES="$licenses" awk '/@COPYRIGHTS@/ { print ENVIRON["COPYRIGHTS"]; next } /@LICENSES@/ { print ENVIRON["LICENSES"]; next } { print }' \
		> $STAGE/$name/.PackageInfo
	package create -C $STAGE/$name "sen_ontology_$name-$version-$revision-any.hpkg"
	echo "created sen_ontology_$name-$version-$revision-any.hpkg"
done
rm -rf $STAGE
