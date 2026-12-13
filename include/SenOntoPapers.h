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
/** The DOI of the paper, bare and lower case (10.1038/nature14539). */
inline constexpr char kIdentifier[] = "dc:identifier";
/** The title of the work. */
inline constexpr char kTitle[] = "dc:title";
/** The names of the authors, separated by commas. */
inline constexpr char kCreator[] = "dc:creator";
/** Keywords, separated by commas. */
inline constexpr char kSubject[] = "dc:subject";
/** Who published the work. */
inline constexpr char kPublisher[] = "dc:publisher";
/** The language of the work, as a code (en, de). */
inline constexpr char kLanguage[] = "dc:language";
/** Day of publication. */
inline constexpr char kDate[] = "dc:date";
/** The kind of work (article, preprint, book-chapter, ...). */
inline constexpr char kKind[] = "dc:type";
/** The journal, conference or repository that the paper was published in. */
inline constexpr char kVenue[] = "dcterms:isPartOf";
/** The page about the paper (abstract and other data), that of its DOI where it has one. */
inline constexpr char kUrl[] = "schema:url";
/** Direct link to a PDF of a free copy, the best one that there is. */
inline constexpr char kContentUrl[] = "schema:contentUrl";
/** How freely the paper can be read (gold, green, hybrid, bronze, diamond or closed). */
inline constexpr char kOaStatus[] = "SEN:oaStatus";
/** How often the paper is cited. */
inline constexpr char kCitationCount[] = "SEN:citationCount";
/** How many pages the document has. */
inline constexpr char kNumberOfPages[] = "schema:numberOfPages";
/** The year of the work that a citation points to. */
inline constexpr char kRelYear[] = "SEN:REL:year";
/** The arXiv id of the paper, without the version (2106.01234; hep-th/9901001 for old ones). */
inline constexpr char kArxivId[] = "SEN:arxivId";
/** The OpenAlex id of the work (W2741809807). */
inline constexpr char kOpenalexId[] = "SEN:openAlexId";
/** The work as a reference list cites it, as text. */
inline constexpr char kBibliographicCitation[] = "dcterms:bibliographicCitation";
/** Why the work is cited (CiTO), e.g. uses method in, obtains background from. */
inline constexpr char kRelIntent[] = "SEN:REL:Intent";
/** Semantic Scholar counts the citation as influential for the citing work. */
inline constexpr char kRelInfluential[] = "SEN:REL:influential";
/** How the text marks the citation ([12], Vaswani2017). */
inline constexpr char kRelMarker[] = "SEN:REL:marker";
/** Which version of the work the file is (preprint, accepted manuscript, version of record). */
inline constexpr char kRelVersionStage[] = "SEN:REL:versionStage";
/** What the publisher calls the notice (correction, erratum, addendum). */
inline constexpr char kRelNoticeType[] = "SEN:REL:noticeType";
/** Day of the notice. */
inline constexpr char kRelNoticeDate[] = "SEN:REL:noticeDate";
/** What a later notice says of the work. */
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
/** The state of a published work, when a later notice changed it. A work without it is as it was published. */
inline constexpr Value kWorkStatus[] = {
	{"retracted", ""},
	{"expression of concern", ""},
	{"superseded", ""},
	{"corrected", ""},
};
inline constexpr unsigned kWorkStatusCount = sizeof(kWorkStatus) / sizeof(kWorkStatus[0]);
/** Why a work cites another one, as terms of the Citation Typing Ontology (CiTO); the term is stored, its words are shown. */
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
/** Which version of a work a file is (the stages of OpenAlex and of the publishers). */
inline constexpr Value kVersionStage[] = {
	{"preprint", ""},
	{"accepted manuscript", ""},
	{"version of record", ""},
	{"erratum", ""},
};
inline constexpr unsigned kVersionStageCount = sizeof(kVersionStage) / sizeof(kVersionStage[0]);
}	// namespace values

namespace mime {
/** Document: Documents that SEN knows more about than their file format tells. */
inline constexpr char kDocument[] = "document";
/** Scientific Paper: A scientific paper (article, preprint, chapter) that has a DOI. */
inline constexpr char kScientificPaper[] = "document/scientific-paper";
/** Abstract: The abstract of a work, as a text of its own. */
inline constexpr char kAbstract[] = "document/abstract";
/** Bibliography: A list of works with what is known of each, as a file of its own (a BibTeX file). */
inline constexpr char kBibliography[] = "document/bibliography";
/** BibTeX Bibliography: a bibliography in the BibTeX format */
inline constexpr char kBibTexFile[] = "text/x-bibtex";
/** Reference: A scholarly work (an article, a preprint, a chapter, a book) as a whole, apart from the files it is published as. */
inline constexpr char kReference[] = "entity/x-vnd.sen-labs.entity.reference";
/** Citation: a work cites another one (CiTO cites); the citation can say where in the cited work (page, section) and why. */
inline constexpr char kCitation[] = "relation/x-vnd.sen-labs.relation.citation";
/** Publication: a file is a publication of a work (schema:exampleOfWork), in one version (preprint, accepted manuscript, version of record). */
inline constexpr char kPublication[] = "relation/x-vnd.sen-labs.relation.example-of-work";
/** Source Institution: the institution that a paper comes from: where its authors worked on it, as the paper names it (schema:sourceOrganization, "the organization on whose behalf the creator was working"; bibliometrics says the institutional affiliation of a paper). The paper says it and holds it; the institution does not list its papers (thousands of them): they are found by query */
inline constexpr char kSourceInstitution[] = "relation/x-vnd.sen-labs.relation.source-institution";
/** Retraction: a notice withdraws a work (CiTO retracts). */
inline constexpr char kRetraction[] = "relation/x-vnd.sen-labs.relation.retracts";
/** Revision: a notice corrects or adds to a work (CiTO updates). */
inline constexpr char kRevision[] = "relation/x-vnd.sen-labs.relation.updates";
/** Supersession: a work replaces an earlier one (a new version or edition of it). */
inline constexpr char kSupersession[] = "relation/x-vnd.sen-labs.relation.supersedes";
}	// namespace mime

}	// namespace papers
}	// namespace onto
}	// namespace sen
