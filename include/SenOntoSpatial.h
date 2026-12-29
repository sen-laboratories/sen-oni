/*
 * Generated from schema/sen-spatial.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoSpatial.h
 * @brief Attribute names and MIME types of the ontology "SEN Spatial": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace spatial {

namespace attr {
/** Name of the place or location. */
inline constexpr char kTitle[] = "dc:title";
/** Alternative, historical, or foreign-language names. */
inline constexpr char kAlternateName[] = "schema:alternateName";
/** Short description of the place. */
inline constexpr char kDescription[] = "dc:description";
/** Short label for the kind of place (e.g., city, café, place of worship). */
inline constexpr char kPlaceType[] = "SEN:placeType";
/** IRI identifying the kind of place (OpenStreetMap tag or Wikidata class). */
inline constexpr char kPlaceTypeUri[] = "schema:additionalType";
/** Official website of the place. */
inline constexpr char kUrl[] = "schema:url";
/** External links for this place (Wikidata, OpenStreetMap, GeoNames, etc.). */
inline constexpr char kSameAs[] = "schema:sameAs";
/** Source page for the place's image (photo, coat of arms, flag, or map). */
inline constexpr char kImage[] = "schema:image";
/** License of the image. */
inline constexpr char kImageLicense[] = "schema:license";
/** Attribution credit required by the image's license. */
inline constexpr char kImageCredit[] = "schema:creditText";
/** Latitude in decimal degrees (WGS 84; positive north). */
inline constexpr char kLatitude[] = "schema:latitude";
/** Longitude in decimal degrees (WGS 84; positive east). */
inline constexpr char kLongitude[] = "schema:longitude";
/** Elevation above sea level in meters. */
inline constexpr char kElevation[] = "schema:elevation";
/** Southern edge of the bounding box (latitude). */
inline constexpr char kBoxSouth[] = "SEN:boxSouth";
/** Northern edge of the bounding box (latitude). */
inline constexpr char kBoxNorth[] = "SEN:boxNorth";
/** Western edge of the bounding box (longitude). */
inline constexpr char kBoxWest[] = "SEN:boxWest";
/** Eastern edge of the bounding box (longitude). */
inline constexpr char kBoxEast[] = "SEN:boxEast";
/** Simplified boundary geometry in Well-Known Text (WKT) format. */
inline constexpr char kGeometry[] = "geo:asWKT";
/** Single-line postal address. */
inline constexpr char kAddress[] = "schema:address";
/** Postal or ZIP code. */
inline constexpr char kPostalCode[] = "schema:postalCode";
/** City, town, or village. */
inline constexpr char kLocality[] = "schema:addressLocality";
/** State, province, or region. */
inline constexpr char kRegion[] = "schema:addressRegion";
/** Two-letter country code (ISO 3166-1). */
inline constexpr char kCountry[] = "schema:addressCountry";
/** Note about this spatial relation. */
inline constexpr char kRelNote[] = "SEN:REL:note";
/** RCC-8 spatial relation code (NTPP, TPP, EC, PO, EQ, DC, etc.). */
inline constexpr char kRcc8[] = "SEN:REL:Rcc8";
/** Distance from the reference place, in meters. */
inline constexpr char kDistance[] = "SEN:REL:Distance";
}	// namespace attr

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmultichar"

/** An attribute that is queried and needs a BFS index on every volume (the type of the index is that of the attribute, a time is indexed as the integer that holds it: sen::IndexTypeOf() of SenAttributes.h). */
struct Index {
	const char* name;
	uint32_t    type;
};
/** The indices of this ontology: created by the ontology installer and by the SEN server on every mounted volume. */
inline constexpr Index kIndices[] = {
	{attr::kLatitude, 'DBLE'},
	{attr::kLongitude, 'DBLE'},
	{attr::kBoxSouth, 'DBLE'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace mime {
/** Place: A named place with its own identity or purpose (city, building, café, mountain), even without exact coordinates. */
inline constexpr char kPlace[] = "entity/x-vnd.sen-labs.entity.place";
/** Location: A geographic position on Earth (point, bounding box, polygon, or address) without a named identity — e.g., where a photo was taken. */
inline constexpr char kLocation[] = "entity/x-vnd.sen-labs.entity.location";
/** Located Near: Links a file or entity to a nearby place or location (such as where a photo was taken or an event takes place). Created manually or by Spaces. */
inline constexpr char kLocatedNear[] = "relation/x-vnd.sen-labs.relation.spatial.located-near";
/** Nearby: Notable points of interest near a place (shops, cafés, sights, transit stops) fetched on demand from OpenStreetMap's Overpass API, with distance in meters. */
inline constexpr char kNearby[] = "relation/x-vnd.sen-labs.relation.spatial.nearby";
/** Within: Lies completely inside another place without touching its border (RCC-8 NTPP); inversely, contains. */
inline constexpr char kWithin[] = "relation/x-vnd.sen-labs.relation.spatial.within";
/** Covered By: Lies inside another place and touches its border (RCC-8 TPP); inversely, covers. */
inline constexpr char kCoveredBy[] = "relation/x-vnd.sen-labs.relation.spatial.covered-by";
/** Touch: Borders touch without overlapping (RCC-8 EC), like two neighboring countries. */
inline constexpr char kTouch[] = "relation/x-vnd.sen-labs.relation.spatial.touch";
/** Overlap: Two places partially overlap while each retains area outside the other (RCC-8 PO). */
inline constexpr char kOverlap[] = "relation/x-vnd.sen-labs.relation.spatial.overlap";
/** Equal: Two places cover the exact same area (RCC-8 EQ). */
inline constexpr char kEqual[] = "relation/x-vnd.sen-labs.relation.spatial.equal";
}	// namespace mime

}	// namespace spatial
}	// namespace onto
}	// namespace sen
