/*
 * Generated from schema/sen-people.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoPeople.h
 * @brief Attribute names and MIME types of the ontology "SEN People": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace people {

namespace attr {
/** Full name, including any title or suffix (e.g., Dr. Ada Lovelace). */
inline constexpr char kName[] = "foaf:name";
/** Given (first) name (e.g., Ada). */
inline constexpr char kGivenName[] = "foaf:givenName";
/** Family (last) name (e.g., Lovelace). */
inline constexpr char kFamilyName[] = "foaf:familyName";
/** Email address. */
inline constexpr char kMbox[] = "foaf:mbox";
/** Phone number, with country code if international (e.g., +43 1 234 5678). */
inline constexpr char kPhone[] = "foaf:phone";
/** Personal website URL (e.g., https://example.org). */
inline constexpr char kHomepage[] = "foaf:homepage";
/** Date of birth. */
inline constexpr char kBirthDate[] = "schema:birthDate";
/** Role or job title (e.g., Researcher, Designer). */
inline constexpr char kJobTitle[] = "schema:jobTitle";
/** Short bio or description. */
inline constexpr char kDescription[] = "dc:description";
/** Where the person lives or is based, as written. */
inline constexpr char kLocation[] = "schema:homeLocation";
/** Company or organization the person works for. */
inline constexpr char kWorksFor[] = "schema:worksFor";
/** Researcher's ORCID iD (e.g., 0000-0002-1825-0097). */
inline constexpr char kOrcid[] = "vivo:orcidId";
/** Links to this person elsewhere (ORCID, Wikidata, OpenAlex, etc.). */
inline constexpr char kSameAs[] = "schema:sameAs";
/** Handle or username on the service (e.g., alice.bsky.social, alice@mastodon.social, GitHub login). */
inline constexpr char kAccountName[] = "foaf:accountName";
/** Service name (Bluesky, GitHub, Matrix, X) or its homepage URL. */
inline constexpr char kAccountService[] = "foaf:accountServiceHomepage";
/** Profile URL, derived from the handle and service. */
inline constexpr char kAccountProfile[] = "foaf:accountProfilePage";
/** Bare ROR ID of the institution (e.g., 04d836q62). */
inline constexpr char kRor[] = "dc:identifier";
/** Alternative names, acronyms, translations, or former names. */
inline constexpr char kAlternateName[] = "schema:alternateName";
/** Institution categories from ROR and OpenAlex. */
inline constexpr char kInstitutionType[] = "SEN:institutionType";
/** City, town, or village where the institution is located. */
inline constexpr char kLocality[] = "schema:addressLocality";
/** Two-letter country code (ISO 3166-1). */
inline constexpr char kCountry[] = "schema:addressCountry";
/** Primary research topics (from OpenAlex), ordered by frequency. */
inline constexpr char kSubject[] = "dc:subject";
/** Number of works indexed in OpenAlex at last enrichment. */
inline constexpr char kWorksCount[] = "SEN:worksCount";
/** Total citations in OpenAlex at last enrichment. */
inline constexpr char kCitationCount[] = "SEN:citationCount";
/** Source page for the person's photo (the file's thumbnail holds the image). */
inline constexpr char kImage[] = "schema:image";
/** License of the photo. */
inline constexpr char kPhotoLicense[] = "schema:license";
/** Attribution credit required by the photo's license. */
inline constexpr char kPhotoCredit[] = "schema:creditText";
/** Source page for the institution's logo (the file's thumbnail holds the image). */
inline constexpr char kLogo[] = "schema:logo";
/** License of the logo. */
inline constexpr char kLogoLicense[] = "schema:license";
/** Attribution credit required by the logo's license. */
inline constexpr char kLogoCredit[] = "schema:creditText";
/** Groups this person belongs to (e.g., Family, Friends). */
inline constexpr char kGroups[] = "vcard:category";
/** Latest status update or microfeed post. */
inline constexpr char kStatus[] = "foaf:status";
/** Timestamp of the latest status update. */
inline constexpr char kStatusDate[] = "SEN:statusDate";
/** Feed URL for the person's posts (RSS, Atom, or ActivityPub outbox). */
inline constexpr char kFeed[] = "foaf:weblog";
/** Contact's name. */
inline constexpr char kBeName[] = "META:name";
/** Contact's company or workplace. */
inline constexpr char kBeCompany[] = "META:company";
/** Street and house number. */
inline constexpr char kBeAddress[] = "META:address";
/** City. */
inline constexpr char kBeCity[] = "META:city";
/** State or region. */
inline constexpr char kBeState[] = "META:state";
/** Postal or ZIP code. */
inline constexpr char kBeZip[] = "META:zip";
/** Country. */
inline constexpr char kBeCountry[] = "META:country";
/** Email address. */
inline constexpr char kBeEmail[] = "META:email";
/** Home phone number. */
inline constexpr char kBeHphone[] = "META:hphone";
/** Mobile phone number. */
inline constexpr char kBeMphone[] = "META:mphone";
/** Work phone number. */
inline constexpr char kBeWphone[] = "META:wphone";
/** Fax number. */
inline constexpr char kBeFax[] = "META:fax";
/** Contact's website. */
inline constexpr char kBeUrl[] = "META:url";
/** Groups the contact belongs to. */
inline constexpr char kBeGroup[] = "META:group";
/** Informal nickname (e.g., "Bob" for Robert). For online handles, use an Account. */
inline constexpr char kNickname[] = "META:nickname";
/** When the relationship started. */
inline constexpr char kRelSince[] = "SEN:REL:since";
/** Notes about the relationship. */
inline constexpr char kRelNote[] = "SEN:REL:note";
/** When the relationship ended (leave blank if ongoing). */
inline constexpr char kRelUntil[] = "SEN:REL:until";
/** Number of works by this institution on this topic (OpenAlex). */
inline constexpr char kRelWorksCount[] = "SEN:REL:worksCount";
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
	{attr::kAccountName, 'CSTR'},
	{attr::kRor, 'CSTR'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** Built-in account services (stored as homepage URLs per foaf:accountServiceHomepage). Other services (like Mastodon servers) can be entered by URL. */
inline constexpr Value kAccountService[] = {
	{"Bluesky", ""},
	{"GitHub", ""},
	{"Matrix", ""},
	{"X", ""},
};
inline constexpr unsigned kAccountServiceCount = sizeof(kAccountService) / sizeof(kAccountService[0]);
/** Institution categories used by ROR and OpenAlex. */
inline constexpr Value kInstitutionType[] = {
	{"Education", ""},
	{"Facility", ""},
	{"Government", ""},
	{"Nonprofit", ""},
	{"Company", ""},
	{"Healthcare", ""},
	{"Funder", ""},
	{"Archive", ""},
	{"Other", ""},
};
inline constexpr unsigned kInstitutionTypeCount = sizeof(kInstitutionType) / sizeof(kInstitutionType[0]);
}	// namespace values

namespace mime {
/** Person: A person. */
inline constexpr char kPerson[] = "entity/x-vnd.sen-labs.entity.person";
/** Contact: A contact from Haiku's People app. */
inline constexpr char kPeoplePerson[] = "application/x-person";
/** Account: An online account (social network, code host, forum) defined by its handle and service, linked to a person via the Account relation. */
inline constexpr char kAccount[] = "entity/x-vnd.sen-labs.entity.account";
/** Organization: A company, club, or named group of people (for universities and research bodies, use Institution). */
inline constexpr char kOrganization[] = "entity/x-vnd.sen-labs.entity.organization";
/** Institution: A university, research institute, lab, library, museum, or other research, education, or cultural body (as defined by ROR and OpenAlex). */
inline constexpr char kInstitution[] = "entity/x-vnd.sen-labs.entity.institution";
/** Personal Relation: General personal relationship ("knows") — parent type for all specific interpersonal relations. */
inline constexpr char kPersonalRelation[] = "relation/x-vnd.sen-labs.relation.person";
/** Acquaintance: People who have met and know each other casually. */
inline constexpr char kAcquaintance[] = "relation/x-vnd.sen-labs.relation.person.acquaintance";
/** Friend: People who share a mutual friendship. */
inline constexpr char kFriend[] = "relation/x-vnd.sen-labs.relation.person.friend";
/** Close Friend: Close, trusted friends. */
inline constexpr char kCloseFriend[] = "relation/x-vnd.sen-labs.relation.person.close-friend";
/** Partner: Life partners or spouses. */
inline constexpr char kPartner[] = "relation/x-vnd.sen-labs.relation.person.partner";
/** Parent: Parent-child relationship. */
inline constexpr char kParent[] = "relation/x-vnd.sen-labs.relation.person.parent";
/** Sibling: People who share a parent. */
inline constexpr char kSibling[] = "relation/x-vnd.sen-labs.relation.person.sibling";
/** Relative: Extended family related by blood or marriage. */
inline constexpr char kRelative[] = "relation/x-vnd.sen-labs.relation.person.relative";
/** Colleague: Peers working in the same organization or field. */
inline constexpr char kColleague[] = "relation/x-vnd.sen-labs.relation.person.colleague";
/** Superior: A manager, supervisor, or lead of another person. */
inline constexpr char kSuperior[] = "relation/x-vnd.sen-labs.relation.person.superior";
/** Mentor: Someone who guides another person's personal or professional growth. */
inline constexpr char kMentor[] = "relation/x-vnd.sen-labs.relation.person.mentor";
/** Collaborator: Peers collaborating on a shared project or effort. */
inline constexpr char kCollaborator[] = "relation/x-vnd.sen-labs.relation.person.collaborator";
/** Client: A client, customer, patient, or student of another person. */
inline constexpr char kClient[] = "relation/x-vnd.sen-labs.relation.person.client";
/** Employment: A person works for an organization. */
inline constexpr char kEmployment[] = "relation/x-vnd.sen-labs.relation.person.employment";
/** Account: Links a person to an online account (FOAF holdsAccount). */
inline constexpr char kHoldsAccount[] = "relation/x-vnd.sen-labs.relation.person.account";
/** Membership: A person belongs to an organization or group. */
inline constexpr char kMembership[] = "relation/x-vnd.sen-labs.relation.person.membership";
/** Affiliation: A researcher's affiliation with an institution (as named on papers, positions, or visits), including role and dates. */
inline constexpr char kAffiliation[] = "relation/x-vnd.sen-labs.relation.person.affiliation";
/** Part Of: A subunit of a larger institution (such as a faculty, department, or lab within a university). */
inline constexpr char kPartOfInstitution[] = "relation/x-vnd.sen-labs.relation.institution.part-of";
/** Research Focus: A research topic associated with an institution (ordered by work count from OpenAlex). */
inline constexpr char kResearchFocus[] = "relation/x-vnd.sen-labs.relation.institution.research-focus";
/** Status: Recent status updates and microfeed posts from a person. */
inline constexpr char kStatusRelation[] = "relation/x-vnd.sen-labs.relation.person.status";
}	// namespace mime

}	// namespace people
}	// namespace onto
}	// namespace sen
