<p align="center">
  <img src="assets/images/sen-oni-logo.jpg" width=360 />
</p>

<h1 align="center">SEN Ontology Native Interface</h1>

<p align="center">
This repository defines entities, their properties and relationships as resources to be consumed by SEN for installation in Haiku and its MIME type based file system featuring custom indexed attributes.
</p>

# About

The aim is to provide a foundation of essential types to work with, so not every user has to start from scratch.
The structure follows a common schema so it can be easily consumed and understood.

Additionally, helpers for relation extraction and navigation, as well as entity and structure extraction may be provided.

Where possible, existing ontologies from schema.org, wikidata and similar should be used as a starting point.
However, they are often too complex and do not always define relations, or use properties instead.

Lastly, also existing definitions from ONI should be reused where possible, and only referenced to indicate dependencies.

Still under development but getting there.

# How it works

The ontologies are written as [LinkML](https://linkml.io) schemas in `schema/` (one per ontology, `sen-core.yaml` is the meta ontology
that the others import). The Haiku resource definitions in `ontologies/` and the C++ headers in `include/` are **generated** from them, see
[generator/README.md](generator/README.md):

```sh
./generate.sh                      # schema -> ontologies/*.rdef, ontology.rdef, include/SenOnto*.h
./install-headers.sh               # on Haiku: installs the headers next to the SEN API (sento)
make                               # on Haiku: builds bin/mime, the MIME type installer
./scripts/oni.sh ontologies/core   # on Haiku: compiles and installs an ontology (MIME types, attribute info, indices)
```

Indices for attributes marked searchable are created on every mounted volume; an index is never removed.


# Packages

Each ontology is a native Haiku package `sen_ontology_<name>` (`core`, `creative_work`, `books`, `movies`, `papers`, `people`, `sourcecode`, `spatial`, `temporal`), the installer is the
package `sen_oni`. They are in the [SEN Labs Kiri repository](https://github.com/sen-laboratories/kiri):

```sh
pkgman add-repo https://kiri.sen-labs.org/x86_64      # once
pkgman install sen_ontology_books                     # brings sen_oni and sen_ontology_core with it
```

An ontology package contains the MIME types of the ontology as compiled resources in `data/sen/ontologies/<name>/`. The MIME
database of the user is changed by the installer `sen_oni`, which the SEN server runs when it starts and when a package is added or
removed (the output is in `~/config/settings/sen/ontologies-update.log`). You can run it yourself, too:

```sh
sen_oni --update            # installs new and changed ontologies, removes those whose package is gone (nothing is done when nothing changed since the last complete update: a fraction of a second)
sen_oni --update --force    # the whole check, also when nothing seems to have changed (a damaged MIME database is repaired)
sen_oni --list              # what is installed
sen_oni --remove books      # removes an ontology and the MIME types that no other ontology provides
sen_oni ontologies/core     # installs an ontology folder from a source tree (rdef files), for development
```

A MIME type that several ontologies provide stays installed until the last of them is removed.

The **entities** of an ontology (its types below `entity/`) become templates of the *New* menu of the file manager: a submenu with the name of the ontology in
`~/config/settings/Tracker/Tracker New Templates`, one empty file of the type for each entity, so that people can make objects of the new types at once. The templates are
marked (`SEN:onto:template`); removing the ontology removes those, and templates that people made or changed are left alone. Ontologies that were installed before get them once.

To build the packages on Haiku (`make` first, the packages are written to the repository root):

```sh
./package.sh                # sen_oni and one package for each ontology; REVISION=2 ./package.sh for a new revision
```

`ONTOLOGY_REVISION` is the revision of the ontology packages (`REVISION` if it is not set). An ontology that changed alone can have a revision of its own: list it in `package/ontology-revisions` (name and revision; it counts
when it is higher than the general one), so that `pkgman` updates that package without a new revision of all of them.

The optional package `journal_fonts` has free fonts for the text of journal entries (the styles of the journal templates name some of them). The fonts are not kept in
this repository: download the families, then run `sh package/journal-fonts/package.sh <folder with them>` on Haiku.

## The people ontology

`people` (`schema/sen-people.yaml`) has the entities **Person**, **Account**, **Organization** and **Institution** (attributes of FOAF and schema.org: name, first and last name, nickname (`META:nickname`, shared with the Contact of People: a short name), e-mail,
phone, homepage, birthday, job title; an Institution (`schema:ResearchOrganization`) is an organization of research, education or culture, a university or a library: kept apart for the research use, the affiliation of an author, the publisher of a work; it has the ROR id, the types of ROR and OpenAlex (a list), city, country and the counts of its works) an Account (`foaf:OnlineAccount`) is an account of a person on a service on the net (`foaf:accountName`: the handle, `foaf:accountServiceHomepage`: the service, `foaf:accountProfilePage`), held by the person through the relation *Account* (`foaf:holdsAccount`), so that several accounts, their service and their pages are data of their own) and the relationships between them, one relation type for each kind, after the Relationship vocabulary (REL, an extension of FOAF):

| | Relation | Labels (and the opposite direction) |
|---|---|---|
| personal | Knows (FOAF), Acquaintance, Friend, Close Friend, Partner | knows / known by, acquainted with, friend of, close friend of, partner of |
| family | Parent, Sibling, Relative | parent of / child of, sibling of, relative of |
| professional | Colleague, Superior, Mentor, Collaborator, Client | colleague of, superior of / subordinate of, mentor of / mentee of, collaborates with, client of / provider of |
| organizations | Employment, Membership (person to organization) | works for / employs, member of / has member |
| research | Affiliation (person to institution, with Since, Until and Role), Part Of (institution to institution), Research Focus (institution to topic, with the number of works), Source Institution (paper to institution, `schema:sourceOrganization`, in the papers ontology) | affiliated with / researchers, part of / has unit, researches / researched by, produced at / produced |

What is the same in both directions has one label; the personal relations have the properties *Since* and *Note*. A new kind is a class in the schema (`is_a: Relation`,
`class_uri` names the term of the vocabulary), so the list can be extended without code.

## Credits

The icon of `document/scientific-paper` (`schema/icons/document.scientific-paper.hex`) is `File_Text_Open.svg` of [haiku-icons](https://github.com/darealshinji/haiku-icons/blob/master/svg/File_Text_Open.svg)
by darealshinji (MIT license), converted to HVIF.

The icon of `entity/x-vnd.sen-labs.entity.account` is the one of the person for now (a placeholder until an icon of its own is made). The Account file of a Bluesky account has the butterfly of Bluesky (`assets/icon-work/bluesky.svg`,
the logo of Bluesky's media kit, a trademark of Bluesky Social PBC, used as its [trademark guidelines](https://bsky.social/about/support/trademarks) allow, with this reference), converted to HVIF; Robin writes it into the file (`sensei/plugins/person-enricher/core/ServiceIcons.h`). The Account file of a handle of the Fediverse has the logo of Mastodon (`assets/icon-work/mastodon.svg`, purple, with the black one `mastodon-black.svg`, from [joinmastodon.org/branding](https://joinmastodon.org/branding), which allows tasteful use in general terms; a trademark of Mastodon gGmbH). The Account file of a GitHub account has the Invertocat of GitHub (`assets/icon-work/github.svg`, black, from [brand.github.com/foundations/logo](https://brand.github.com/foundations/logo)); GITHUB, the GITHUB logo design and the INVERTOCAT logo design are trademarks of GitHub, Inc., registered in the United States and other countries. GitHub's page says: "No adaptation or use of any kind of any of our registered trademarks or copyrights, or any other contents of this website, is allowed without the express written permission of GitHub, Inc." GitHub's list of what to do and not to do (the same page) allows the Invertocat as a social button that links to a GitHub profile and to show an integration with GitHub, in the official, unmodified versions (black or white), less prominently than one's own logo, without suggesting affiliation or endorsement, and not as the logo of one's own project. The icon of an Account file at GitHub is the official black Invertocat, unmodified, and marks an account that links to its profile on GitHub; it is not the logo of SEN and says nothing of affiliation. This reading of the guidelines is the owner's to confirm; the icon can be dropped with one line (`core/ServiceIcons.h` in Robin). The Account file of a Matrix ID (`@alice:matrix.org`) has the logo of Matrix (`assets/icon-work/matrix.svg`, from [matrix.org/branding](https://matrix.org/branding): its paths were made absolute for the converter). *This logo is based on a trademark of The Matrix.org Foundation. Use of this logo does not imply endorsement or affiliation.* ([matrix.org](https://matrix.org)) The Account file of an account at X has the logo of X (`assets/icon-work/x.svg`, from X's [brand toolkit](https://about.x.com/en/who-we-are/brand-toolkit), in black: the file is white; a trademark of X Corp.). The toolkit page says only that whoever uses the logo agrees to follow X's Trademark Guidelines, Terms of Service and policies; its "Brand Guidelines" link points back to the same page, so there are no concrete rules to follow (checked 2026-12-02). The logo is used unaltered in shape, in black, only to mark an account at X; the owner is to confirm this before a release, or the icon is dropped (the file then has the icon of its type).

The icon of `entity/x-vnd.sen-labs.entity.institution` (`schema/icons/x-vnd.sen-labs.entity.institution.hex`) was drawn by Gregor B. Rosenauer with Google Gemini (Neon) as co-author
(`ontologies/papers/images/institution.svg`), converted to HVIF.
