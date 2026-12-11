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
/** The title of the work. */
inline constexpr char kTitle[] = "dc:title";
/** What the work is about. */
inline constexpr char kDescription[] = "dc:description";
/** The genres of the work. */
inline constexpr char kGenre[] = "schema:genre";
/** The date of the first publication or performance. */
inline constexpr char kDatePublished[] = "schema:datePublished";
/** The languages of the work (the original one first), as language codes. */
inline constexpr char kInLanguage[] = "schema:inLanguage";
/** Where else the work is known (Wikidata, IMDb, TMDB, OpenLibrary), as a list of IRIs. The Wikidata item is what the plugin Hashi starts from. */
inline constexpr char kSameAs[] = "schema:sameAs";
/** The names of the authors of the play, when the people are not entities of their own. */
inline constexpr char kAuthor[] = "schema:author";
/** The names of the directors when they are not entities of their own. */
inline constexpr char kDirector[] = "schema:director";
/** The company that staged the production. */
inline constexpr char kTheaterCompany[] = "schema:producer";
/** The names of the composers when they are not entities of their own. */
inline constexpr char kComposer[] = "schema:composer";
/** When the performance starts. */
inline constexpr char kStartDate[] = "schema:startDate";
/** When the performance ends. */
inline constexpr char kEndDate[] = "schema:endDate";
/** Where the performance takes place (the venue), as text. A place of the spatial ontology is linked as a relation. */
inline constexpr char kLocation[] = "schema:location";
/** How the work was adapted - a film or stage adaptation, a novelization, a radio play, a libretto, a game, a remake, a translation. */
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
/** How a work was adapted (the property Kind of the relation Adaptation; optional, and a kind that is not here can be typed). The kind says what the adapting work is of the original, so a novel that a film is made into is a novelization. Where Wikidata has an item for the kind it is the meaning of the value. */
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
/** Play: a play, the written dramatic work (a staging of it is a Theatrical Production) */
inline constexpr char kPlay[] = "entity/x-vnd.sen-labs.entity.play";
/** Theatrical Production: a staging of a play, with its director, company and season. It is based on the play (the relation Adaptation, of the kind stage adaptation), and a performance of it is an event. */
inline constexpr char kTheatricalProduction[] = "entity/x-vnd.sen-labs.entity.theatrical-production";
/** Theater Event: one performance of a play or a stage production, on a day, at a venue. It has the time attributes of an event (start, end, location) but is no Event of the temporal ontology, which this one does not need; the play or production that it performs is linked with a relation */
inline constexpr char kTheaterEvent[] = "entity/x-vnd.sen-labs.entity.theater-event";
/** Music Composition: a piece of music as a work (a recording or a score of it is a file) */
inline constexpr char kMusicComposition[] = "entity/x-vnd.sen-labs.entity.music-composition";
/** Radio Play: a radio drama or an audio play */
inline constexpr char kRadioPlay[] = "entity/x-vnd.sen-labs.entity.radio-play";
/** Video Game: a video game */
inline constexpr char kVideoGame[] = "entity/x-vnd.sen-labs.entity.video-game";
/** Adaptation: a work is based on another one (schema:isBasedOn): a movie on a novel or a play, a novel on a play, a series on a comic, a stage production on a play. The source is the work that adapts, the target the one it is based on. */
inline constexpr char kAdaptation[] = "relation/x-vnd.sen-labs.relation.adaptation";
}	// namespace mime

}	// namespace creative_work
}	// namespace onto
}	// namespace sen
