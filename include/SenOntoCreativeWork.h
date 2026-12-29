/*
 * Generated from schema/sen-creative-work.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoCreativeWork.h
 * @brief Attribute names and MIME types of the ontology "SEN Creative Work": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace creative_work {

namespace attr {
/** Title of the work. */
inline constexpr char kTitle[] = "dc:title";
/** Brief description of the work. */
inline constexpr char kDescription[] = "dc:description";
/** Genres of the work. */
inline constexpr char kGenre[] = "schema:genre";
/** Date of first publication or performance. */
inline constexpr char kDatePublished[] = "schema:datePublished";
/** Languages of the work (original first), as language codes. */
inline constexpr char kInLanguage[] = "schema:inLanguage";
/** External links for this work (Wikidata, IMDb, TMDB, OpenLibrary). Hashi uses the Wikidata link as its starting point. */
inline constexpr char kSameAs[] = "schema:sameAs";
/** Author names when not linked as separate Person entities. */
inline constexpr char kAuthor[] = "schema:author";
/** Director names when not linked as separate Person entities. */
inline constexpr char kDirector[] = "schema:director";
/** Theater company that staged the production. */
inline constexpr char kTheaterCompany[] = "schema:producer";
/** Composer names when not linked as separate Person entities. */
inline constexpr char kComposer[] = "schema:composer";
/** Start time of the performance. */
inline constexpr char kStartDate[] = "schema:startDate";
/** End time of the performance. */
inline constexpr char kEndDate[] = "schema:endDate";
/** Performance venue as text. Link a spatial Place entity via a relation for full location data. */
inline constexpr char kLocation[] = "schema:location";
/** Kind of adaptation (film or stage adaptation, novelization, radio play, libretto, game, remake, translation). */
inline constexpr char kRelAdaptationKind[] = "SEN:REL:Kind";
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
	{attr::kStartDate, 'TIME'},
	{attr::kEndDate, 'TIME'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** How a work was adapted (optional; custom values allowed). Describes what the new work is relative to the original (e.g., a novel based on a film is a novelization). */
inline constexpr Value kAdaptationKind[] = {
	{"film adaptation", "Q1257444"},
	{"television adaptation", ""},
	{"stage adaptation", ""},
	{"novelization", "Q2421000"},
	{"comic adaptation", ""},
	{"radio play", ""},
	{"opera libretto", ""},
	{"game adaptation", ""},
	{"remake", "Q31235"},
	{"translation", ""},
};
inline constexpr unsigned kAdaptationKindCount = sizeof(kAdaptationKind) / sizeof(kAdaptationKind[0]);
}	// namespace values

namespace mime {
/** Play: A written dramatic work (for a specific staging, use Theatrical Production). */
inline constexpr char kPlay[] = "entity/x-vnd.sen-labs.entity.play";
/** Theatrical Production: A specific staging of a play with its director, company, and season. Linked to the play via an Adaptation relation. */
inline constexpr char kTheatricalProduction[] = "entity/x-vnd.sen-labs.entity.theatrical-production";
/** Theater Event: A single performance of a play or stage production on a specific date and venue, linked to the underlying work. */
inline constexpr char kTheaterEvent[] = "entity/x-vnd.sen-labs.entity.theater-event";
/** Music Composition: A musical work as a composition (recordings or scores are separate files). */
inline constexpr char kMusicComposition[] = "entity/x-vnd.sen-labs.entity.music-composition";
/** Radio Play: A radio drama or audio play. */
inline constexpr char kRadioPlay[] = "entity/x-vnd.sen-labs.entity.radio-play";
/** Video Game: A video game. */
inline constexpr char kVideoGame[] = "entity/x-vnd.sen-labs.entity.video-game";
/** Adaptation: Indicates one work is based on another (schema:isBasedOn), such as a movie based on a novel. Source is the adaptation; target is the original. */
inline constexpr char kAdaptation[] = "relation/x-vnd.sen-labs.relation.adaptation";
}	// namespace mime

}	// namespace creative_work
}	// namespace onto
}	// namespace sen
