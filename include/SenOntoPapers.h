/*
 * Generated from schema/sen-papers.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoPapers.h
 * @brief Attribute names and MIME types of the ontology "SEN Papers": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace papers {

namespace attr {
/** Bare lowercase DOI of the paper (e.g., 10.1038/nature14539). */
inline constexpr char kIdentifier[] = "dc:identifier";
/** Title of the work. */
inline constexpr char kTitle[] = "dc:title";
/** Comma-separated author names. */
inline constexpr char kCreator[] = "dc:creator";
/** Comma-separated keywords. */
inline constexpr char kSubject[] = "dc:subject";
/** Publisher of the work. */
inline constexpr char kPublisher[] = "dc:publisher";
/** Language of the work, as a language code (e.g., en, de). */
inline constexpr char kLanguage[] = "dc:language";
/** Publication date. */
inline constexpr char kDate[] = "dc:date";
/** Kind of work (article, preprint, book-chapter, etc.). */
inline constexpr char kKind[] = "dc:type";
/** Journal, conference, or repository where the paper was published. */
inline constexpr char kVenue[] = "dcterms:isPartOf";
/** Landing page for the paper (usually its DOI page). */
inline constexpr char kUrl[] = "schema:url";
/** Direct link to the best available free PDF copy. */
inline constexpr char kContentUrl[] = "schema:contentUrl";
/** Open-access status (gold, green, hybrid, bronze, diamond, or closed). */
inline constexpr char kOaStatus[] = "SEN:oaStatus";
/** Number of times this paper has been cited. */
inline constexpr char kCitationCount[] = "SEN:citationCount";
/** Number of pages in the document. */
inline constexpr char kNumberOfPages[] = "schema:numberOfPages";
/** Publication year of the cited work. */
inline constexpr char kRelYear[] = "SEN:REL:year";
/** arXiv identifier without version suffix (e.g., 2106.01234 or hep-th/9901001). */
inline constexpr char kArxivId[] = "SEN:arxivId";
/** OpenAlex work ID (e.g., W2741809807). */
inline constexpr char kOpenalexId[] = "SEN:openAlexId";
/** Formatted bibliographic citation as plain text. */
inline constexpr char kBibliographicCitation[] = "dcterms:bibliographicCitation";
/** Reason the work is cited (CiTO), e.g., uses method in or obtains background from. */
inline constexpr char kRelIntent[] = "SEN:REL:Intent";
/** Marked by Semantic Scholar as an influential citation. */
inline constexpr char kRelInfluential[] = "SEN:REL:influential";
/** In-text citation marker (e.g., [12] or Vaswani2017). */
inline constexpr char kRelMarker[] = "SEN:REL:marker";
/** Publication stage of the file (preprint, accepted manuscript, version of record). */
inline constexpr char kRelVersionStage[] = "SEN:REL:versionStage";
/** Publisher's label for the notice (e.g., correction, erratum, addendum). */
inline constexpr char kRelNoticeType[] = "SEN:REL:noticeType";
/** Date of the notice. */
inline constexpr char kRelNoticeDate[] = "SEN:REL:noticeDate";
/** Current status from a subsequent notice (e.g., retracted, corrected). */
inline constexpr char kStatus[] = "bibo:status";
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
	{attr::kIdentifier, 'CSTR'},
	{attr::kArxivId, 'CSTR'},
	{attr::kOpenalexId, 'CSTR'},
	{attr::kStatus, 'CSTR'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** Status of a published work when altered by a later notice. Empty means unchanged since publication. */
inline constexpr Value kWorkStatus[] = {
	{"retracted", ""},
	{"expression of concern", ""},
	{"superseded", ""},
	{"corrected", ""},
};
inline constexpr unsigned kWorkStatusCount = sizeof(kWorkStatus) / sizeof(kWorkStatus[0]);
/** Reason one work cites another, using Citation Typing Ontology (CiTO) terms. */
inline constexpr Value kCitationIntent[] = {
	{"cites", ""},
	{"cites as evidence", ""},
	{"cites for information", ""},
	{"cites as data source", ""},
	{"obtains background from", ""},
	{"uses method in", ""},
	{"uses data from", ""},
	{"uses conclusions from", ""},
	{"supports", ""},
	{"extends", ""},
	{"updates", ""},
	{"agrees with", ""},
	{"disagrees with", ""},
	{"critiques", ""},
	{"discusses", ""},
	{"reviews", ""},
};
inline constexpr unsigned kCitationIntentCount = sizeof(kCitationIntent) / sizeof(kCitationIntent[0]);
/** Publication stage of a file (following OpenAlex and publisher conventions). */
inline constexpr Value kVersionStage[] = {
	{"preprint", ""},
	{"accepted manuscript", ""},
	{"version of record", ""},
	{"erratum", ""},
};
inline constexpr unsigned kVersionStageCount = sizeof(kVersionStage) / sizeof(kVersionStage[0]);
}	// namespace values

namespace mime {
/** Document: Documents enriched with semantic metadata beyond their file format. */
inline constexpr char kDocument[] = "document";
/** Scientific Paper: A scientific paper (article, preprint, or chapter) with a DOI. */
inline constexpr char kScientificPaper[] = "document/scientific-paper";
/** Abstract: Standalone text file holding the abstract of a work. */
inline constexpr char kAbstract[] = "document/abstract";
/** Bibliography: A bibliography file listing works and their metadata (such as a BibTeX file). */
inline constexpr char kBibliography[] = "document/bibliography";
/** BibTeX Bibliography: A bibliography in BibTeX format. */
inline constexpr char kBibTexFile[] = "text/x-bibtex";
/** Reference: A scholarly work (article, preprint, chapter, book) as an abstract entity, independent of individual files. */
inline constexpr char kReference[] = "entity/x-vnd.sen-labs.entity.reference";
/** Citation: One work cites another (CiTO cites), optionally noting page, section, and citation intent. */
inline constexpr char kCitation[] = "relation/x-vnd.sen-labs.relation.citation";
/** Publication: Links a file to the scholarly work it publishes (schema:exampleOfWork), with version stage. */
inline constexpr char kPublication[] = "relation/x-vnd.sen-labs.relation.example-of-work";
/** Source Institution: Institution where the authors conducted the work (schema:sourceOrganization). Stored on the paper; an institution's papers are found via query. */
inline constexpr char kSourceInstitution[] = "relation/x-vnd.sen-labs.relation.source-institution";
/** Retraction: A notice retracting a published work (CiTO retracts). */
inline constexpr char kRetraction[] = "relation/x-vnd.sen-labs.relation.retracts";
/** Revision: A notice correcting or updating a published work (CiTO updates). */
inline constexpr char kRevision[] = "relation/x-vnd.sen-labs.relation.updates";
/** Supersession: A newer work or edition replacing an earlier one. */
inline constexpr char kSupersession[] = "relation/x-vnd.sen-labs.relation.supersedes";
}	// namespace mime

}	// namespace papers
}	// namespace onto
}	// namespace sen
