/*
 * Generated from schema/sen-movies.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoMovies.h
 * @brief Attribute names and MIME types of the ontology "SEN Movies": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace movies {

namespace attr {
/** Scene within the movie. */
inline constexpr char kScene[] = "SEN:REL:scene";
/** Starting chapter. */
inline constexpr char kChapterStart[] = "SEN:REL:chapterStart";
/** Ending chapter. */
inline constexpr char kChapterEnd[] = "SEN:REL:chapterEnd";
/** Start timestamp in the movie, in seconds. */
inline constexpr char kTimeStart[] = "schema:startOffset";
/** End timestamp in the movie, in seconds. */
inline constexpr char kTimeEnd[] = "schema:endOffset";
/** Title of the movie. */
inline constexpr char kTitle[] = "dc:title";
/** Original-language title, if different. */
inline constexpr char kOriginalTitle[] = "schema:alternateName";
/** First release date. */
inline constexpr char kReleaseDate[] = "schema:datePublished";
/** Runtime as an ISO 8601 duration (e.g., PT2H28M). */
inline constexpr char kDuration[] = "schema:duration";
/** Director names when not linked as separate Person entities. */
inline constexpr char kDirector[] = "schema:director";
/** Main cast names when not linked as separate Person entities. */
inline constexpr char kActor[] = "schema:actor";
/** Brief synopsis of the movie. */
inline constexpr char kDescription[] = "dc:description";
/** Movie genres. */
inline constexpr char kGenre[] = "schema:genre";
/** Languages of the movie (original first), as language codes. */
inline constexpr char kInLanguage[] = "schema:inLanguage";
/** Countries of production. */
inline constexpr char kCountryOfOrigin[] = "schema:countryOfOrigin";
/** URL of the poster page (the file's thumbnail holds the poster image). */
inline constexpr char kImage[] = "schema:image";
/** License or source of the poster image. */
inline constexpr char kPosterLicense[] = "schema:license";
/** External links for this movie (Wikidata, IMDb, TMDB, Letterboxd). */
inline constexpr char kSameAs[] = "schema:sameAs";
}	// namespace attr

namespace mime {
/** Movie: A movie. */
inline constexpr char kMovie[] = "entity/x-vnd.sen-labs.entity.movie";
/** Movie Medium: Physical movie media (VHS, DVD, Blu-ray). */
inline constexpr char kMovieMedium[] = "entity/x-vnd.sen-labs.entity.movie.medium";
/** Movie Reference: Reference to a timestamp, chapter, or scene in a movie. */
inline constexpr char kMovieReference[] = "relation/x-vnd.sen-labs.relation.movie.reference";
}	// namespace mime

}	// namespace movies
}	// namespace onto
}	// namespace sen
