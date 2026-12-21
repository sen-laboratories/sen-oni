# sen-oni icon work

`oni-logo_simplified.svg` is the logo as the owner traced it. Two drawings in one HVIF, chosen by the size (level of detail = size / 64): **under about 19 px a 16x16 pixel icon**
(`oni-pixel-16.svg`, the grid in `onipx.py`, needs `shapely`) and **from there the logo**, `oni-flat.svg` (`python3 flat.py oni-logo_simplified.svg oni-flat.svg`: 81 shapes, 128 paths).
`lodtool oni.hvif oni-pixel-16.svg 99 0 0.3 0  oni-flat.svg 0 0.3 4 0.3` (`lodtool.cpp`) joins them; `oni.hvif` is 29 KB, `oni.iom` the same for Icon-O-Matic, `oni-renders-haiku.png` shows how Haiku draws it.

Where it is used: the notification of `sen_oni` (`scripts/oni.sh`, the command `notify`, group SEN) passes `--icon`, which takes a file: `assets/images/oni.png` (64 px, rendered from `oni-flat.svg`; the
package installs it as `data/sen_oni/oni.png`). The MIME-type tool (`sen_mime`) shows nothing itself.

## Where the drawings are

The drawings of the types of the ontologies `papers` and `creative_work` are with their ontology, in `ontologies/<name>/images` (they are not part of the packages). The commands below
are run in that folder, the hex files are in `schema/icons`.

## Institution (`institution.svg`)

`institution.svg` is the drawing of the icon of the entity type Institution (a building with columns, a clock in the pediment, the network of the relations as nodes and lines: 64x64 units, gradients, strokes,
ellipses with a rotation). `svg2hvif.py` reads paths and gradients in the units of the drawing only, so `sento/tools/svg-prepare.py` makes the drawing one that it reads (every shape a path, a stroke a shape of its own,
the gradients of the bounding box ones in the units of the drawing; needs `shapely`):

    python3 sento/tools/svg-prepare.py institution.svg /tmp/institution-flat.svg
    python3 sento/tools/svg2hvif.py /tmp/institution-flat.svg --rdef | grep '^\s*\$"' > ../../schema/icons/x-vnd.sen-labs.entity.institution.hex

65 shapes, 9 KB. One drawing for all sizes: from 32 px it reads well, at 16 px it is the building without the network.

The drawing is by Gregor B. Rosenauer, made with Google Gemini (Neon) as co-author.

## Reference, Citation, Publication, Affiliation

In `ontologies/papers/images`: `reference.svg` (a catalogue card with the nodes of a graph, the entity type Reference), `citation.svg` (two papers, an arrow from one to the other and quotation marks, the relation
Citation), `publication.svg` (a card and the paper that publishes it, the relation Publication) and `affiliation.svg` (a person and the building of an institution, the relation
Affiliation) are one set in one style, the owner's drawings. `citation.svg` here differs from the original for small sizes: the drawing fills
the canvas with heavier outlines, the quotation marks are larger, the text lines and soft shadows are gone. They have polygons, lines, strokes and gradients of the bounding box, so
`sento/tools/svg-prepare.py` (needs `shapely`) makes each one that `svg2hvif.py` reads:

    python3 sento/tools/svg-prepare.py reference.svg /tmp/reference-flat.svg
    python3 sento/tools/svg2hvif.py /tmp/reference-flat.svg --rdef | grep '^\s*\$"' > ../../schema/icons/x-vnd.sen-labs.entity.reference.hex

| drawing | file in `schema/icons` | size |
| --- | --- | --- |
| `reference.svg` | `x-vnd.sen-labs.entity.reference.hex` | 4.7 KB |
| `citation.svg` | `x-vnd.sen-labs.relation.citation.hex` | 6.9 KB |
| `publication.svg` | `x-vnd.sen-labs.relation.example-of-work.hex` | 5.5 KB |
| `affiliation.svg` | `x-vnd.sen-labs.relation.person.affiliation.hex` | 7.8 KB |

Checked with Haiku's renderer at 16, 32, 64 and 128 px.

## Retraction, Revision, Supersession (`paper-*.svg`)

The owner's drawings in `ontologies/papers/images` for the relations between works and their notices, made with the same two commands:

| drawing | file in `schema/icons` | size |
| --- | --- | --- |
| `paper-retraction.svg` | `x-vnd.sen-labs.relation.retracts.hex` | 10 KB |
| `paper-revision.svg` | `x-vnd.sen-labs.relation.updates.hex` | 6 KB |
| `paper-supersession.svg` | `x-vnd.sen-labs.relation.supersedes.hex` | 6 KB |

## Context, Topic, Label

`context.svg` (a room with its walls and a smaller room inside it, linked nodes: the context), `topic.svg` (a compass: the topic) and `label.svg` (a tag: the label) are the owner's
drawings for the classification types; Topic and Label are calm enough for list views. The same two commands as above make them (`svg-prepare.py` also draws the strokes of paths
with arcs, which `topic.svg` has):

| drawing | file in `schema/icons` |
| --- | --- |
| `context.svg` | `x-vnd.sen-labs.entity.context.hex` |
| `topic.svg` | `x-vnd.sen-labs.entity.topic.hex` |
| `label.svg` | `x-vnd.sen-labs.entity.label.hex` |

## Bibliography (`bibliography.svg`)

The logo of the Habibi plugin (`sensei/plugins/habibi/images/habibi-logo.svg`, the owner's drawing), also the icon of the semantic type Bibliography and of BibTeX files. Made with the
same two commands into `schema/icons/document.bibliography.hex` (11 KB).

## Creative works (`entity-*.svg`, `relation-adaptation.svg`)

The owner's drawings for the ontology `creative_work`, made into HVIF with the same two commands (`sento/tools/svg-prepare.py`, then `svg2hvif.py --rdef`; `svg-prepare.py` needs `shapely`, which the
`.venv-linkml` of the repository has):

| drawing | file in `schema/icons` | used by |
| --- | --- | --- |
| `entity-play.svg` | `x-vnd.sen-labs.entity.play.hex` | Play |
| `entity-theatrical-production.svg` | `x-vnd.sen-labs.entity.theatrical-production.hex` | Theatrical Production |
| `entity-theater-event.svg` | `x-vnd.sen-labs.entity.theater-event.hex` | Theater Event |
| `relation-adaptation.svg` | `x-vnd.sen-labs.relation.adaptation.hex` | the relation Adaptation (replaces the earlier icon) |
| `entity-creative-work.svg` | `x-vnd.sen-labs.entity.creative-work.hex` | Music Composition, Radio Play, Video Game (until they have icons of their own) |

## Document (`document.svg`)

The owner's drawing of the supertype `document` (a sheet of paper with a yellow one behind it), made into HVIF with the same two commands: `schema/icons/document.hex` (1.8 KB), used by the type `document` itself (`icon: document` in `sen-papers.yaml`); the types below it that have no icon of their own show it as well.
