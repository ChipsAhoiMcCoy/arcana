// How the Personas and Shadows look (included by look_text.cpp), written from renders of the game's own 3D models
// and textures (research tools, 2026-11-17). Model keys: Ps<group>_<variant> a Persona's, Em<family>_<variant> a
// Shadow's (BP_Em<family>_<variant>; siblings of one family are recolours), Human_<name> a person fought.
const Model kModels[] = {
  {"Em0001_000",  // 検証用のマーヤ
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Pinned to the hump by little silver bolts is a teal-blue mask of a "
        "long face: round black eyeholes, a straight nose, a small downturned mouth and the numeral I on its brow."},
  {"Em0001_001",  // Merciless Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Across the hump, where eyes would be, sits a small magenta "
        "half-mask flaring out at the sides like butterfly wings, with narrow, heavy-lidded eye slits and the "
        "numeral II at one edge. Below it the ooze is blank."},
  {"Em0001_002",  // Frivolous Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. On the hump sits a cream-white mask shaped like a crown, three "
        "sharp points standing up along its top, edged in thin gold, the numeral III on its brow and its eyes "
        "closed in two curved lines."},
  {"Em0001_003",  // Haughty Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is lavender-purple, marked IV: shadowed eyeholes under a "
        "fan of spiked prongs that rays out above like a crown of thorns, and two long curved prongs sweeping down "
        "past the chin like tusks."},
  {"Em0001_004",  // ?
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a steel-blue oval, wide at the brow and narrowing to a "
        "point at the chin, marked V, with two small slanted diamond eyeholes and a larger diamond hole for a "
        "mouth, hanging open like a yawn."},
  {"Em0001_005",  // ?
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a rosy pink face marked VI, the brows tilted up at "
        "their inner ends over drooping, half-closed eyes and a small mouth turned down."},
  {"Em0001_006",  // Ill-Fated Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a bright yellow plate shaped like a knight's shield, "
        "faceless but for two heavy black bars bent down at their inner ends like a pair of lowered brows, with the "
        "numeral VII small at the top."},
  {"Em0001_007",  // ?
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a deep royal-blue face, smooth like a statue's, with "
        "almond eyeholes, a fine straight nose and full closed lips, a small white diamond outlined on the brow "
        "beside the numeral XI."},
  {"Em0001_008",  // Desirous Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is burnt orange and round, marked IX, with a single dark "
        "hole at its centre ringed by a raised rim like one wide staring eye, and below it a jaw of long grooves "
        "like the teeth of a skull."},
  {"Em0001_009",  // Imprudent Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a glossy emerald-green oval marked X, its two eyes "
        "black spirals stacked one above the other and joined by a looping line, over a huge black crescent grin "
        "that runs almost from edge to edge."},
  {"Em0001_010",  // Bigoted Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a pale sage-green shield with a pointed chin and no "
        "face at all, only a bold black cross running down and across it, arrow-pointed at top and bottom, with the "
        "numeral VIII above."},
  {"Em0001_011",  // Devious Maya
        "A puddle of black ooze spread wide across the floor, a low hump rising at its centre and two long, thin "
        "arms reaching straight up out of it, knobbly as dead branches, each hand splayed with needle-tipped "
        "fingers and a hooked thorn for a thumb. Its mask is a soft slate-grey face, round and puffy like a "
        "sleeper's, with a creased brow, heavy eyelids shut, a broad flat nose and the numeral XII low on the "
        "cheeks where a mouth would be."},
  {"Em0011_000",  // White Hand
        "A giant gloved hand standing upside down on its four fingertips like legs, its thumb jutting out to one "
        "side, and rising from its wrist a short neck and a black egg-shaped head. The glove is crisp white, and "
        "down the back of the hand runs a cream tuxedo shirtfront, finely pleated, with three dark buttons, a "
        "little red bow tie at the collar. Bolted over the face with silver spikes is a long teal-blue mask marked "
        "I, round black eyeholes, a long straight nose and a small downturned mouth."},
  {"Em0011_001",  // Pink Hand
        "A giant gloved hand standing upside down on its four fingertips like legs, its thumb jutting out to one "
        "side, a short neck and a black egg-shaped head rising from the wrist. This glove is fluffy pink knitwear "
        "patterned with white leafy flowers, with a frilled pink lace cuff standing up around the neck over a "
        "gold-filigree necklace crusted with pearls and studs, and on one finger a gold ring set with a huge "
        "faceted aqua gem. Bolted over the face with silver spikes is the long teal-blue mask marked I, round black "
        "eyeholes over a small downturned mouth."},
  {"Em0011_002",  // Black Hand
        "A giant gloved hand standing upside down on its four fingertips like legs, its thumb jutting out to one "
        "side, a short neck and a black egg-shaped head rising from the wrist. This glove is glossy black leather, "
        "a spiked metal collar ringing the neck, and down the back of the hand runs a grey leather panel edged with "
        "silver studs and fastened by three buttons shaped like tiny skulls. Bolted over the face with silver "
        "spikes is the long teal-blue mask marked I, round black eyeholes over a small downturned mouth."},
  {"Em0011_003",  // Foot Soldier
        "A giant gloved hand standing upside down on its four fingertips like legs, its thumb jutting out to one "
        "side, a short neck and an egg-shaped head rising from the wrist, glove and head alike a pale silvery "
        "white. A tall, tightly pleated ivory ruff stands around the neck above a white lace jabot, and down the "
        "back of the hand runs a royal-blue panel embroidered with gold scrollwork and crossed by three gold "
        "braids, like a courtier's doublet. Bolted over the face with silver spikes is the long teal-blue mask "
        "marked I, round black eyeholes over a small downturned mouth."},
  {"Em0011_004",  // Final Checkmate
        "A giant gloved hand standing upside down on its four fingertips like legs, its thumb jutting out to one "
        "side, a short neck and an egg-shaped head rising from the wrist, all of it gleaming gold. Red piping "
        "traces a waistcoat front down the back of the hand, closed with three round red buttons, a small red bow "
        "tie sits at the neck, and every fingertip ends in a glossy red-painted nail. Bolted over the face with "
        "silver spikes is the long teal-blue mask marked I, round black eyeholes over a small downturned mouth."},
  {"Em0012_000",  // Laughing Table
        "A small table draped in cloth, with four objects floating one above another over it. The table stands on "
        "thin dark legs that splay out into curling feet, its cloth a dusty grey-brown with a faint cobweb pattern "
        "and a frayed, striped hem, and bolted to its front is a long teal-blue mask marked I, round black eyeholes "
        "over a small downturned mouth. Above it hang a plain pewter goblet, a single-edged steel blade standing "
        "point-up out of it, a flat dark disc, and on top a gnarled wooden club with a lumpy knob."},
  {"Em0012_001",  // Grievous Table
        "A small table draped in cloth, with four objects floating one above another over it. The table stands on "
        "thin dark legs that splay into curling feet, its cloth a harlequin pattern of red and black diamonds "
        "hemmed in gold, a long teal-blue mask marked I bolted to its front. Above it hang a black goblet ringed "
        "with red flame-shaped points, a red-hilted sword with a blade of amber crystal, a flat red disc, and on "
        "top a gnarled wooden crook curled like a question mark around a red orb."},
  {"Em0012_002",  // Angry Table
        "A small table draped in cloth, with four objects floating one above another over it. The table stands on "
        "thin dark legs that splay into curling feet, its cloth split down the middle, red and royal blue in front, "
        "yellow and black behind, with a heavy gold fringe, a long teal-blue mask marked I bolted to its front. "
        "Above it hang a tan goblet banded with dark triangles, a straight steel sword with a gold crossguard, a "
        "flat gold disc, and on top a gnarled wooden crook shod in silver."},
  {"Em0012_003",  // Terminal Table
        "A small table draped in cloth, with four objects floating one above another over it. The table stands on "
        "pale silver legs that splay into curling feet, its cloth white lace, a long teal-blue mask marked I bolted "
        "to its front. Above it hang a dark blue-black goblet shaped like a wine glass, a slender silver rapier "
        "with an ornate swept hilt rising from it, a thin silver disc, and on top a slim navy rod banded in gold, "
        "crowned with a small gold cross and ending in a spike."},
  {"Em0013_000",  // Magical Magus
        "A tall robed figure in a jester's hood, standing before a vast black shape that rises into two gigantic "
        "hands, their long fingers spread wide on either side like a curtain thrown open. Its long robe falls in "
        "bold black and white stripes, the flared sleeves trimmed in studded navy, small white hands held open at "
        "its sides. A studded navy collar meets at a round gold cross brooch, and a navy sash hangs to the hem. A "
        "white two-pointed hood curls down into horns, a gold ring at each tip, around the long teal-blue mask "
        "marked I."},
  {"Em0013_001",  // Venomous Magus
        "A tall robed figure in a jester's hood, standing before a vast black shape that rises into two gigantic "
        "hands, their long fingers spread wide on either side like a curtain thrown open. Its robe is candy-pink "
        "scattered with purple stars, the wide sleeves lined in orange-gold, pink hands open at its sides. A gold "
        "collar set with green gems meets at a round brooch of teal stones, and a pink sash hangs to the hem. A "
        "starry pink two-pointed hood curls down into horns, a gold ring at each tip, around the long teal-blue "
        "mask marked I."},
  {"Em0013_002",  // Prime Magus
        "A tall robed figure in a jester's hood, standing before a vast black shape that rises into two gigantic "
        "hands, their long fingers spread wide on either side like a curtain thrown open. Its robe is deep crimson "
        "striped in darker red, the wide sleeves cuffed in gold, cream hands open at its sides. A gold collar set "
        "with purple stones meets at a jewelled brooch, and a gold band of purple gems runs to the hem. A crimson "
        "two-pointed hood curls down into horns, a gold ring at each tip, around the long teal-blue mask marked I."},
  {"Em0013_003",  // Grand Magus
        "A tall robed figure in a jester's hood, standing before two gigantic hands that spread their long fingers "
        "wide on either side, but here they are pale, mint fading to sky blue, and the mass beneath them blushes "
        "lavender and pink toward the floor. Its robe shimmers in stripes of buttery yellow and aqua, the wide "
        "sleeves trimmed in silver, aqua hands open at its sides, a silver collar studded with teal. A "
        "mint-and-yellow two-pointed hood curls down into horns, a silver ring at each tip, around the long "
        "teal-blue mask marked I."},
  {"Em0021_000",  // Loathsome Tiara
        "A floating head with no body, only a long curtain of wavy charcoal-black hair pouring down beneath it and "
        "splitting into ragged, tentacle-like points. The dark grey face is blank but for a rose-pink domino mask "
        "cut like butterfly wings, edged in silver, a small numeral II scratched beside one eye. Above it towers a "
        "headdress twice its height in dusky rose-pink: two huge open loops like the finger holes of a pair of "
        "scissors, flanking an almond-shaped panel of olive gold with nested ridges, all set on a spiked gold "
        "coronet studded with rivets."},
  {"Em0021_001",  // Grieving Tiara
        "A floating head with no body, only a long curtain of wavy charcoal-black hair pouring down beneath it and "
        "splitting into ragged, tentacle-like points. The dark grey face is blank but for a rose-pink domino mask "
        "cut like butterfly wings, edged in silver, a small numeral II scratched beside one eye. Above it towers a "
        "headdress twice its height in polished silver: two huge open loops like the finger holes of a pair of "
        "scissors, flanking an almond-shaped panel of deep glossy teal, on a silver coronet whose points are edged "
        "in bright teal."},
  {"Em0021_002",  // Mage Soldier
        "A floating head with no body, only a long curtain of wavy charcoal-black hair pouring down beneath it and "
        "splitting into ragged, tentacle-like points. The dark grey face is blank but for a rose-pink domino mask "
        "cut like butterfly wings, edged in silver, a small numeral II scratched beside one eye. Above it towers a "
        "headdress twice its height in royal violet piped with fine gold lines: two huge open loops like the finger "
        "holes of a pair of scissors, flanking an almond-shaped panel of dull pewter grey, set on a spiked gold "
        "coronet."},
  {"Em0021_003",  // Shouting Tiara
        "A floating head with no body, only a long curtain of wavy pale lilac-grey hair pouring down beneath it and "
        "splitting into ragged, tentacle-like points, the face itself a pale lavender grey. It is blank but for a "
        "rose-pink domino mask cut like butterfly wings, edged in silver, a small numeral II scratched beside one "
        "eye. Above it towers a headdress twice its height in creamy bone-beige: two huge open loops like the "
        "finger holes of a pair of scissors, flanking an almond-shaped panel of deep wine red, on a crimson coronet "
        "studded with silver."},
  {"Em0022_000",  // Tome of Atrophy
        "A floating head with no body, a long mane of wavy indigo-violet hair hanging beneath it in ragged, "
        "tentacle-like locks. The dark grey face is blank but for a rose-pink butterfly-wing domino mask edged in "
        "silver. On its head sits a teal-green crown with gold leaf-shaped points, and rising from it a tall "
        "arching hoop of riveted bronze topped with a spearhead finial, framing a thick book standing upright: "
        "brown leather, an olive-green panel on its cover and a raised cross within."},
  {"Em0022_001",  // Tome of Persecution
        "A floating head with no body, a long mane of wavy candy-pink hair hanging beneath it in ragged, "
        "tentacle-like locks that deepen to magenta at the tips. The dark grey face is blank but for a rose-pink "
        "butterfly-wing domino mask edged in silver. On its head sits a pale blue crown with leafy green points, "
        "and rising from it a tall arching hoop of riveted moss-green metal topped with a silver finial, framing a "
        "thick book standing upright: a mauve-pink tome with a sky-blue panel and a bright gold cross on its cover."},
  {"Em0022_002",  // Silent Book
        "A floating head with no body, a long mane of wavy dark navy-blue hair hanging beneath it in ragged, "
        "tentacle-like locks. The dark grey face is blank but for a rose-pink butterfly-wing domino mask edged in "
        "silver. On its head sits a steel-blue crown set with small red stones, and rising from it a tall arching "
        "hoop of riveted steel-blue metal topped with a spearhead finial, framing a thick book standing upright: "
        "charcoal-black, a blood-red panel on its cover and a darker red cross within."},
  {"Em0022_003",  // Morbid Book
        "A floating head with no body, a long mane of wavy pale cream-blonde hair hanging beneath it in ragged, "
        "tentacle-like locks, the face a light grey. It is blank but for a rose-pink butterfly-wing domino mask "
        "edged in silver. On its head sits a teal and navy crown with gold points, and rising from it a tall "
        "arching hoop of riveted brass topped with a spearhead finial, framing a thick book standing upright: "
        "silvery white, a gold panel on its cover and a raised gold cross within."},
  {"Em0023_000",  // Tranquil Idol
        "A slender woman of smooth dark slate grey, sitting cross-legged on a floating stepped pedestal of dark "
        "stone that narrows to a point beneath her like an upside-down pyramid, long, thin arms reaching down to "
        "its edge. She is nude and smooth as a doll, no nipples on her breasts, her groin featureless above her "
        "crossed ankles, her face blank below a rose-pink butterfly-wing domino mask. A crimson veil edged in gold "
        "covers her head like a hood and hangs down her back, leaving her front bare, then spreads into wide wings "
        "across the stone, above a green band of bronze studs."},
  {"Em0023_001",  // Liberating Idol
        "A slender woman of smooth dusky grey, sitting cross-legged on a floating stepped pedestal of magenta stone "
        "that narrows to a point beneath her, long, thin arms reaching down to its edge. She is nude and smooth as "
        "a doll, no nipples on her breasts, her groin featureless above her crossed ankles, her face blank below a "
        "rose-pink butterfly-wing domino mask. A pale sea-green veil hangs from her head down her back, leaving her "
        "front bare, and spreads wide across the stone. Behind her rises a tall magenta throne-back with an indigo "
        "panel, crowned by a great spoked wheel with a golden sunburst at its hub."},
  {"Em0023_002",  // Ruinous Idol
        "A slender woman of smooth charcoal grey, sitting cross-legged on a floating stepped pedestal of tarnished "
        "brass, long, thin arms reaching down to its edge. She is nude and smooth as a doll, no nipples on her "
        "breasts, her groin featureless above her crossed ankles, her face blank below a rose-pink butterfly-wing "
        "domino mask. A cream veil traced in gold hangs down her back, leaving her front bare, and spreads wide "
        "across the brass. Behind her a brass throne-back with a royal-blue panel is topped by two spoked wheels "
        "stacked in a blue oval, a crescent moon at the upper hub, a sunburst at the lower, a star either side."},
  {"Em0023_003",  // Vehement Idol
        "A slender woman of smooth icy pale blue, sitting cross-legged on a floating stepped pedestal of sea-green "
        "stone ringed with coloured jewels, long, thin arms reaching down to its edge. She is nude and smooth as a "
        "doll, no nipples on her breasts, her groin featureless above her crossed ankles, her face blank below a "
        "rose-pink butterfly-wing domino mask. A long peachy-blonde veil falls like hair down her back and beside "
        "her body, leaving her front bare, turning pink where it spreads across the stone. Behind her a pale blue "
        "throne-back with an olive-gold panel is crowned by a silvery full moon in navy rings, star-tipped rays "
        "bursting from it."},
  {"Em0023_004",  // ?
        "A slender woman of smooth deep teal green, sitting cross-legged on a floating stepped pedestal of "
        "weathered bronze whose point breaks off into raw rock, long, thin arms reaching down to its edge. She is "
        "nude and smooth as a doll, no nipples on her breasts, her groin featureless above her crossed ankles, her "
        "face blank below a rose-pink butterfly-wing domino mask. A pale blue hood falls into a gold-edged "
        "royal-blue veil down her back, leaving her front bare, spread wide across the stone. Behind her a bronze "
        "throne-back frames a silver tablet carved with script, ivy spilling over it, crowned by two stacked wheels "
        "of sun and moon."},
  {"Em0031_000",  // Lightning Eagle
        "A great raven-black bird of prey standing upright on long scaly legs with red-tipped talons, huge ragged "
        "wings spread wide and a long tail sweeping behind. Over its dark, beak-like face sits an ivory mask with "
        "closed eyes and a top cut into crown points, the numeral III on its brow and a small gold ring at one "
        "cheek. A white frilled ruff circles its throat, a tall scarlet heart-shaped collar rises behind its head, "
        "and its breast is wrapped in a smooth red bodice like a gown."},
  {"Em0031_001",  // Dark Eagle
        "A great raven-black bird of prey standing upright on long scaly legs with dark red talons, huge ragged "
        "wings spread wide and a long tail sweeping behind. Over its dark, beak-like face sits an ivory mask with "
        "closed eyes and a top cut into crown points, the numeral III on its brow and a small gold ring at one "
        "cheek. Behind its head rise two tall, slender violet blades like a hare's ears over a dark red ruff, and "
        "its breast is laced into a purple corset trimmed with red frills."},
  {"Em0031_002",  // Jupiter Eagle
        "A great black bird of prey with a faint green sheen, standing upright on long scaly legs with grey talons, "
        "huge ragged wings spread wide and a long tail sweeping behind. Over its dark, beak-like face sits an ivory "
        "mask with closed eyes and a top cut into crown points, the numeral III on its brow and a small gold ring "
        "at one cheek. Behind its head opens a huge round fan of grey-green metal ringed with rivet holes, over a "
        "pleated grey ruff, and its breast is armoured in a silver plated bodice."},
  {"Em0031_003",  // Eternal Eagle
        "A great pale bird of prey standing upright on long legs, broad-winged, its feathers a soft greenish ivory "
        "that burn to rusty orange at the wingtips and along a long, sweeping tail, its talons turquoise. Behind "
        "its head rises a huge bubblegum-pink heart, like the standing collar of a court gown, and a pink bodice "
        "hugs its breast under a white pleated ruff. Its face is an ivory mask with closed eyes, a tall crown-like "
        "point, the numeral III on its brow and a small gold ring at one cheek."},
  {"Em0032_000",  // Creation Relic
        "A woman carved in warm, grain-streaked wood, seated upright on a tall throne of dark iron-grey stone set "
        "with small clear crystals down its back, a small wooden child held against her chest in one arm while her "
        "other hand lifts a heavy iron ball before her. Her long hair falls to her shoulders from under a tall "
        "flat-topped hat, and her face is hidden by an ivory mask with closed eyes, a crown-like point and the "
        "numeral III on the brow. Behind the throne float long, slender iron spearheads in five stacked rows, all "
        "pointing forward at its back."},
  {"Em0032_001",  // Constancy Relic
        "A woman carved as a weathered statue, seated upright on a tall throne of glossy black stone studded with "
        "small clear crystals down its back. Her robe and tall flat-topped hat are a mottled jade green like old "
        "bronze, her skin and flowing hair a blue-grey, and she cradles a small grey child against her chest while "
        "her other hand lifts a pale tan ball. An ivory mask with closed eyes, a crown-like point and the numeral "
        "III hides her face. Long spearheads of glassy pale green float behind the throne in five stacked rows, "
        "pointing forward at its back."},
  {"Em0032_002",  // Heartless Relic
        "A woman carved as a statue, seated upright on a tall throne of glossy black stone set with small clear "
        "crystals down its back. Her robe and tall flat-topped hat are a deep navy blue, her skin and long, flowing "
        "hair a chalky pale grey, and a small grey child clings to her chest in one arm while her other hand lifts "
        "a dark grey ball. An ivory mask with closed eyes, a crown-like point and the numeral III hides her face. "
        "Long, slender white-silver spearheads float behind the throne in five stacked rows, pointing forward at "
        "its back."},
  {"Em0032_003",  // Change Relic
        "A woman carved entirely from pale cream limestone, seated upright on a stone throne: her robe, her long "
        "hair, her tall flat-topped hat, the small child held to her chest and the throne all one weathered stone. "
        "Behind the throne bursts a great fan of flat stone rays, a sunburst crowned by one tall central spike that "
        "towers over her head. In her free hand she lifts a small golden ball, and her face is hidden by a pinkish "
        "ivory mask with closed eyes, a crown-like point and the numeral III. Long stone spearheads float behind it "
        "all in five stacked rows, pointing forward."},
  {"Em0032_004",  // ?
        "A woman carved as a statue, seated upright on a tall throne of dusky purple stone set with small clear "
        "crystals down its back. Her robe and tall flat-topped hat are a dull khaki gold trimmed with dusky purple, "
        "her skin and long, flowing hair pale grey. One arm holds a small grey child to her chest; the other hand "
        "lifts a bright red ball, round and glossy as an apple. An ivory mask with closed eyes, a crown-like point "
        "and the numeral III hides her face. Long silver spearheads float behind the throne in five stacked rows, "
        "pointing forward at its back."},
  {"Em0033_000",  // Elegant Mother
        "A tall, slender woman with a featureless black body, sitting at one end of an ornate chaise longue, both "
        "long bare legs held straight out along it above the seat, clawed hands dangling over its sides. The chaise "
        "is bottle-green upholstery framed in copper-brown wrought scrolls. A floor-length navy-violet coat with "
        "gold piping and a huge shaggy tawny fur collar hangs open, baring her torso: smooth breasts with no "
        "nipples, her lap hidden by her raised legs, pearls and gold chains at her throat. An ivory mask with "
        "closed eyes, a crown-like point and the numeral III sits under a tall black hat, straight magenta locks at "
        "her cheeks."},
  {"Em0033_001",  // Regal Mother
        "A tall, slender woman with a featureless black body, sitting at one end of a plum-purple chaise longue "
        "framed in silver-grey wrought iron, both long bare legs held straight out along it above the seat, clawed "
        "hands hanging over its sides. Behind it fan black spikes webbed with sheer fins shading from lime green to "
        "sea blue, flecked orange at the edges. Her floor-length crimson coat, lilac-furred at collar and cuffs, "
        "hangs open over a bare torso, smooth breasts with no nipples, pearls at her throat. A tall lilac hat sits "
        "over long honey-brown hair and an ivory mask with closed eyes, a crown-like point and the numeral III."},
  {"Em0033_002",  // Lascivious Lady
        "A tall, slender woman with a featureless black body, sitting at one end of a tiger-striped chaise longue "
        "framed in gold scrollwork, both long bare legs held straight out along it above the seat, clawed hands "
        "hanging over its sides. Behind it fans a huge spread of dark purple spikes webbed with white fins spotted "
        "in black. Her floor-length coat and tall hat are leopard print, the collar and cuffs smoky grey fur, the "
        "coat hanging open over a bare torso, smooth breasts with no nipples, pearls at her throat. Long purple "
        "hair frames an ivory mask with closed eyes, a crown-like point and the numeral III."},
  {"Em0033_003",  // Divine Mother
        "A tall, slender woman with a featureless lilac-grey body, sitting at one end of a lavender chaise longue "
        "framed in pale silver scrollwork, both long bare legs held straight out along it above the seat, clawed "
        "hands resting over its sides. Behind her rises a full peacock's tail, green feathers with blue and gold "
        "eyes, violet at the roots. Her floor-length pale mint coat, trimmed with feathery mint fur, hangs open "
        "over a bare torso, smooth breasts with no nipples, pearls at her throat. A tall mint hat sits over long "
        "blonde hair and an ivory mask with closed eyes, a crown-like point and the numeral III."},
  {"Em0041_000",  // Grave Beetle
        "A huge rhinoceros beetle standing high on four pairs of black, jagged legs, its domed shell cracked all "
        "over like old glaze in mottled purple and moss green and splashed with streaks of blood red. From its "
        "snout a long horn curves up and back like a swan's neck, balancing on its tip a lavender half mask with "
        "hollow eye slots, the numeral IV on its brow and five barbed spikes fanning up like a crown. Pale, bulging "
        "eyes sit low on its head, and thin smoky wings jut straight out sideways."},
  {"Em0041_001",  // Adamant Beetle
        "A huge rhinoceros beetle standing high on four pairs of dark, thorny legs, its smooth shell a deep "
        "crimson-maroon like polished lacquer. A band of gold key pattern runs around the edge of its wing case, "
        "and a jagged gold crown set with tiny blue stones sits on its back where a rider would sit. From its snout "
        "a long horn curves up and back, balancing on its tip a lavender half mask with hollow eye slots, the "
        "numeral IV on its brow and five barbed spikes. Its eyes are glossy pink domes, and pale tan wings jut "
        "straight out sideways."},
  {"Em0041_002",  // Golden Beetle
        "A huge rhinoceros beetle standing high on four pairs of black, thorny legs. Its head and thorax are "
        "armoured in bright gold, and its wing case is deep navy embroidered in purple, teal and gold swirls like a "
        "blanket. On its back sits a full crown: crimson velvet under gold arches studded with jewels, a white fur "
        "band at the base and a jewelled cross on top. A long gold horn curves up from its snout, holding high a "
        "lavender half mask with hollow eyes, the numeral IV and five barbed spikes."},
  {"Em0041_003",  // Emperor Beetle
        "A huge rhinoceros beetle in shimmering pastel blue, violet and mint, standing on four pairs of pale, "
        "almost white, spiky legs. Unlike its plainer kin it has two extra horns, long curved tusks rising from its "
        "thorax and arching forward to meet in a point above its head, draped with strings of teal, lilac and "
        "yellow beads like a festival archway. A row of round turquoise stones studs its wing case. Its snout horn "
        "curves up beneath the arch, holding the same lavender half mask with hollow eyes, the numeral IV and five "
        "barbed spikes."},
  {"Em0041_004",  // ?
        "A huge rhinoceros beetle in bold scarlet, standing high on four pairs of dark, thorny legs, its wing case "
        "covered in curling gold swirls and edged in gold. A jagged crown of bright green rimmed with gold sits on "
        "its back, and its eyes are round green gems. Its wings jut straight out sideways, fading from red through "
        "orange to green tips. From its snout a long red horn curves up and back, holding high a lavender half mask "
        "with hollow eye slots, the numeral IV and five barbed spikes."},
  {"Em0042_000",  // ?
        "A headless knight on a dragon steed, his armour hollow: gunmetal-grey plates with flared, pointed shoulder "
        "guards and a gold-patterned chest band hang in place with empty air between them, a dark blue scarf "
        "streaming behind. Where the head should be floats a lavender half mask with hollow eyes, the numeral IV "
        "and five barbed spikes. His mount has a long armoured dragon's head with one horn, a spiky mane and red "
        "eyes, its body hidden under a navy caparison trimmed in gold and hung with purple diamond jewels. He bears "
        "a long lance and a small round shield."},
  {"Em0042_001",  // Champion Knight
        "A headless knight on a dragon steed, his armour hollow: dark violet-grey plates with flared, pointed "
        "shoulder guards and a gold-patterned chest band hang in place with empty air between them, a crimson scarf "
        "streaming behind. Where the head should be floats a lavender half mask with hollow eyes, the numeral IV "
        "and five barbed spikes. His mount has a long armoured dragon's head with one horn, a spiky mane and red "
        "eyes, its body draped in a deep crimson caparison trimmed in gold and hung with steel-grey diamond charms. "
        "He bears a dark lance and a small round shield."},
  {"Em0042_002",  // Demented Knight
        "A headless knight on a dragon steed, almost wholly black, his armour hollow: blue-black plates with "
        "flared, pointed shoulder guards and a pale-patterned chest band hang in place with empty air between them, "
        "a dark plum scarf streaming behind. Where the head should be floats a lavender half mask with hollow eyes, "
        "the numeral IV and five barbed spikes. His mount is black too, its studded dragon head horned and "
        "spiky-maned with red eyes, under a deep purple caparison edged in red and white braid and hung with purple "
        "diamond charms. He bears a black lance and a small round shield."},
  {"Em0042_003",  // Intrepid Knight
        "A headless knight on a dragon steed, all pale, his armour hollow: frosty mint-white plates with flared, "
        "pointed shoulder guards and a red-patterned chest band hang in place with empty air between them, a vivid "
        "violet scarf streaming behind. Where the head should be floats the same lavender half mask with hollow "
        "eyes, the numeral IV and five barbed spikes. His mount is bone white, its dragon head crested with one "
        "long horn and a spiky mane, under a pale lilac-grey caparison trimmed in red and hung with purple charms. "
        "He bears a red-banded grey lance and a small round shield."},
  {"Em0043_000",  // Haunted Castle
        "A walking crag with a castle on its summit: a towering column of grey rock wound with ledges like a "
        "twisted tooth, narrowing below into two thick stony legs with an arch between them. A narrow stair winds "
        "around it, little gatehouses cling to its sides and black cannon barrels poke out in every direction. On "
        "top stands a grey stone castle with battlements, an arched door and turrets under purple roofs and "
        "pennants. From the keep rises a black hooded head wearing a lavender mask with hollow eyes, the numeral IV "
        "and a sunburst of barbed spikes."},
  {"Em0043_001",  // Isolated Castle
        "A walking crag with a castle on its summit: a towering column of rock furred with bright green moss, wound "
        "with ledges and narrowing below into two thick legs with an arch between them. A narrow stair winds up it, "
        "little gatehouses cling to its sides and dark cannons poke out all around. On top stands a sandy, "
        "honey-coloured stone castle with battlements, an arched door and turrets under brick-red roofs and "
        "pennants. From the keep rises a black hooded head wearing a lavender mask with hollow eyes, the numeral IV "
        "and a sunburst of barbed spikes."},
  {"Em0043_002",  // Death Castle
        "A walking crag with a castle on its summit, its rock a blood crimson, wound with ledges and narrowing "
        "below into two thick legs with an arch between them. A red stair winds up it, and black cannons banded in "
        "red poke out from ports framed with red crosses. On top stands a grey stone castle with battlements, an "
        "arched door and turrets under dark red roofs and pennants. From the keep rises a black hooded head wearing "
        "a lavender mask with hollow eyes, the numeral IV and a sunburst of barbed spikes."},
  {"Em0043_003",  // Comeback Castle
        "A walking crag with a castle on its summit, all in pale tones: a towering column of soft lilac-grey rock "
        "wound with ledges like a twisted tooth, narrowing below into two thick legs with an arch between them, a "
        "faint purple stair winding up it. Bronze cannons banded in gold poke out all around. On top stands a "
        "weathered white stone castle with battlements, an arched door and turrets under blue-violet roofs and tan "
        "pennants. From the keep rises a cream-white hooded head wearing an orchid-pink mask with hollow eyes, the "
        "numeral IV and a sunburst of barbed spikes."},
  {"Em0051_000",  // Trance Twins
        "Two gaunt, identical figures standing side by side, skewered together: three long iron rods, each with an "
        "arrowhead at one end and fletching-like crossbars at the other, run through the iron collars at their "
        "necks, the cuffs at their wrists and the shackles at their ankles. Each has charcoal skin, a close "
        "olive-brown skullcap, round disc-like ears and long bony hands hanging limp, in a drab olive-brown monk's "
        "robe with a cowl and a rope belt. Each face is a blue oval mask with the numeral V, slanted eye slits and "
        "a gaping triangular mouth, bolted on."},
  {"Em0051_001",  // ?
        "Two gaunt, identical figures standing side by side, skewered together by three long dark iron rods, each "
        "with an arrowhead and fletching-like crossbars, run through the blue-violet collars at their necks, the "
        "cuffs at their wrists and the shackles at their ankles. Each has dark charcoal skin, a bald head, round "
        "disc-like ears and bony hands hanging limp, in a black robe with a short purple shoulder cape trimmed in "
        "lilac and a purple sash. Each face is a blue oval mask with the numeral V, slanted eye slits and a gaping "
        "triangular mouth, bolted on."},
  {"Em0051_002",  // Death Twins
        "Two gaunt, identical figures standing side by side, skewered together by three long brass rods, each with "
        "an arrowhead and fletching-like crossbars, run through the brass collars at their necks, the cuffs at "
        "their wrists and the shackles at their ankles. Each has dark charcoal skin, round disc-like ears and a "
        "small red skullcap banded in gold, in crimson robes piped in gold with a wide panel of black and gold "
        "filigree down the front, like a cardinal's finery. Each face is a blue oval mask with the numeral V, "
        "slanted eye slits and a gaping triangular mouth, bolted on."},
  {"Em0051_003",  // Crazy Twins
        "Two gaunt, identical figures standing side by side, skewered together by three long olive-brass rods, each "
        "with an arrowhead and fletching-like crossbars, run through the pale sea-green collars at their necks, the "
        "cuffs at their wrists and the shackles at their ankles. Unlike their kin they have pale ash-grey skin, "
        "with bald heads, round disc-like ears and bony hands hanging limp, in off-white cowled robes woven with a "
        "faint damask pattern and tied with an olive cord. Each face is a blue oval mask with the numeral V, "
        "slanted eye slits and a gaping triangular mouth, bolted on."},
  {"Em0052_000",  // Corrupt Tower
        "A towering totem of three huge stone heads stacked one upon another, dark grey, eyes closed, each smaller "
        "than the one below and seated inside the open mitre of the head beneath it. The mitres are crimson "
        "bishops' hats in gold frames, banded with gold studded with blue stones, a column of gems up the front, "
        "purple above green. The topmost face wears a blue oval mask with slanted eye slits, bolted to the head, "
        "beneath the tallest mitre, its gold front worked like a sunburst around a large purple gem over two green."},
  {"Em0052_001",  // Dogmatic Tower
        "A towering totem of three huge stone heads stacked one upon another, dark grey, eyes closed, each smaller "
        "than the one below and seated inside the open mitre of the head beneath it. The mitres are ivory-cream "
        "bishops' hats in gold frames, banded with gold squares studded with little red stones, a gold medallion "
        "set with rubies on each front. The topmost face wears a blue oval mask with slanted eye slits, bolted to "
        "the head, beneath the tallest mitre, its gold sunburst panel carrying a column of three red gems."},
  {"Em0052_002",  // Pagoda of Disaster
        "A towering totem of three huge stone heads stacked one upon another, dark grey, eyes closed, each smaller "
        "than the one below and seated inside the open mitre of the head beneath it. The mitres are glossy black "
        "bishops' hats framed in silver, banded with silver squares set with violet stones, a silver medallion of "
        "red gems on each front. The topmost face wears a blue oval mask with slanted eye slits, bolted to the "
        "head, beneath the tallest mitre, its silver sunburst panel carrying a column of three red gems."},
  {"Em0052_003",  // Fanatic Tower
        "A towering totem of three huge heads stacked one upon another, chalky white like marble statues, eyes "
        "closed, each smaller than the one below and seated inside the open mitre of the head beneath it. The "
        "mitres are royal blue laced with gold filigree hearts and curls, and on each front stands a large oval "
        "mirror in a gold frame with spiky flourishes and a green gem below. The topmost face wears a blue oval "
        "mask with slanted eye slits, bolted to the head, beneath the tallest mitre, a green bead at its tip."},
  {"Em0052_004",  // ?
        "A towering totem of three huge heads stacked one upon another, eyes closed, each smaller than the one "
        "below and seated inside the open mitre of the head beneath it. The heads are pale sea green, their white "
        "faces streaked by thin green lines running down from the eyes like dried tears. The mitres are deep green "
        "with gold flame-like swirls, gold zigzag bands and a cream spine studded with red gems. The topmost face "
        "wears a bolted blue oval mask with slanted eye slits, under a mitre ending in a gold spearpoint set with a "
        "red gem."},
  {"Em0053_000",  // Blue Sigil
        "A priest walled inside a giant book: huge tan parchment pages, dense with black script under curled "
        "initials, enclose him on every side in two tiers, a narrow slit between them showing the figure within. He "
        "wears a teal-blue cassock with silver cross-shaped clasps, a white stole edged in gold and dotted with "
        "blue flowers, a dark navy cape, and a round brooch of a gold square stone ringed by blue gems and pearls. "
        "A tall white mitre with gold crosses tops a blue mask with the numeral V, slanted eyes and a gaping "
        "beak-like mouth."},
  {"Em0053_001",  // Red Sigil
        "A priest walled inside a giant book: huge ashen grey pages, dense with black script under curled initials, "
        "enclose him on every side in two tiers, a narrow slit between them showing him, and small black feathered "
        "wings on curling stems peek out at his sides. He wears a black cassock with bone-white cross-shaped "
        "clasps, a crimson cape, and a round brooch of a red square stone ringed by lilac pearls. His tall black "
        "mitre carries silver crosses and spikes above a blue mask with the numeral V, slanted eyes and a gaping "
        "beak-like mouth."},
  {"Em0053_002",  // Cultist of the Storm
        "A priest walled inside a giant book: huge pages of dark wine red, dense with black script under curled "
        "initials, enclose him on every side in two tiers, a narrow slit between them showing the figure within. He "
        "wears an emerald green cassock with gold cross-shaped clasps, a deep blue stole, a green cape, and a round "
        "brooch of a gold square stone ringed by green gems and pearls. His tall green mitre carries gold crosses "
        "above a blue mask with the numeral V, slanted eyes and a gaping beak-like mouth."},
  {"Em0053_003",  // Cultist of Death
        "A priest walled inside a giant book: huge white pages, dense with black script under curled initials, "
        "enclose him on every side in two tiers, a narrow slit between them showing him, and small pink feathered "
        "wings on gold curls peek out at his sides. He wears a white cassock with lilac cross-shaped clasps, a hot "
        "pink stole, and a round brooch of a teal stone ringed in pearls. His tall mitre is bubblegum pink, banded "
        "and spiked in silver, above a blue mask with the numeral V, slanted eyes and a gaping beak-like mouth."},
  {"Em0061_000",  // Jealous Cupid
        "A small, plump cherub of pure shadow, the size of a toddler, standing slack with its round belly pushed "
        "out, its stubby legs, long-fingered hands and feathered wings all a dull charcoal black. Its whole face is "
        "a hot pink mask stamped with a pale VI on the brow and bolted round the edge with steel clasps to a black "
        "hood; the eyes droop half-shut and the little mouth hangs open in a small O. One hand dangles a pale "
        "silver bow with curled scroll ends and arrows tipped with hearts, pointing at the floor."},
  {"Em0061_001",  // Enslaved Cupid
        "A small, plump cherub of shadow, the size of a toddler, standing slack with its round belly pushed out, in "
        "a skin-tight black body striped down the sides and legs with royal blue. Its wings fade from dark teal at "
        "the root to bright sky blue at the tips. Its whole face is a hot pink mask stamped with a pale VI and "
        "bolted with steel clasps to a black hood; the eyes droop half-shut and the little mouth hangs open in a "
        "small O. One hand dangles a violet bow with curled ends and blue-shafted arrows tipped with violet hearts."},
  {"Em0061_002",  // Devoted Cupid
        "A small, plump cherub of shadow, the size of a toddler, standing slack with its round belly pushed out, in "
        "a skin-tight black body striped down the sides and legs with deep magenta. Its wings fade from black at "
        "the root to hot pink at the tips. Its whole face is a hot pink mask stamped with a pale VI and bolted with "
        "steel clasps to a black hood; the eyes droop half-shut and the little mouth hangs open in a small O. One "
        "hand dangles a candy-pink bow with curled ends and black-shafted arrows tipped with bright red hearts."},
  {"Em0061_003",  // Luckless Cupid
        "A small, plump cherub, the size of a toddler, standing slack with its round belly pushed out, its body, "
        "stubby legs and long-fingered hands a glassy mint aqua under a white hood. Its wings shimmer in pastels, "
        "lilac at the root through pale green and yellow to warm orange tips. Its whole face is a crimson-pink mask "
        "stamped with a pale VI and bolted with gold clasps; the eyes droop half-shut and the little mouth hangs "
        "open in a small O. One hand dangles a gold bow with curled ends and arrows tipped with gold hearts."},
  {"Em0062_000",  // Lustful Snake
        "A long serpent held rigidly upright, taller than a person and straight as a spear, its pitch-black body "
        "finely ringed, tapering to a needle point below and a small blunt head above. A tiny crimson-pink mask "
        "with slit eyes sits on the back of its head. Hung on either side of it like charms on a cord are two flat "
        "ornaments: in front a magenta ring above a cross with arrowhead arms and a heart at its foot, the sign of "
        "woman, and behind a steel-blue ring above a downward arrow, the sign of man."},
  {"Em0062_001",  // Immoral Snake
        "A long serpent held rigidly upright, taller than a person and straight as a spear, black down its front, "
        "its back and sides striped in narrow bands of magenta and violet. Its small blunt head carries a tiny "
        "crimson-pink mask with slit eyes at the back. Hung on either side of it are two flat ornaments: in front a "
        "magenta ring above a cross with arrowhead arms and a heart at its foot, the sign of woman, and behind a "
        "dusky indigo ring above a downward arrow, the sign of man."},
  {"Em0062_002",  // Carnal Snake
        "A long serpent held rigidly upright, taller than a person and straight as a spear, smooth black in front, "
        "its back sheathed in a mesh of blood-red scales like fishnet stretched over shadow. Its small blunt head "
        "carries a tiny crimson-pink mask with slit eyes at the back. Hung on either side of it are two flat "
        "ornaments: in front a polished silver ring above a cross with arrowhead arms and a heart at its foot, the "
        "sign of woman, and behind a black iron ring engraved with runes above a downward arrow, the sign of man."},
  {"Em0062_003",  // Invasive Serpent
        "A long serpent held rigidly upright, taller than a person and straight as a spear, its whole body a pale "
        "cream like old ivory, finely ridged, tapering to a needle point below and a small blunt head above, with a "
        "tiny crimson-pink slit-eyed mask at the back. Hung on either side of it are two flat ornaments that "
        "shimmer like mother-of-pearl: in front a ring above a cross with arrowhead arms and a heart at its foot, "
        "the sign of woman, washed in pink and lilac, and behind a ring above a downward arrow, the sign of man, in "
        "mint, blue and cyan."},
  {"Em0062_004",  // ?
        "A long serpent held rigidly upright, taller than a person and straight as a spear, deep teal down its "
        "front, its back covered in small overlapping scales of leaf green. Its small blunt head carries a tiny "
        "crimson-pink slit-eyed mask at the back. Hung on either side of it are two flat ornaments of engraved "
        "bronze: in front a ring above a cross with arrowhead arms and a heart at its foot, the sign of woman, and "
        "behind a ring above a downward arrow, the sign of man."},
  {"Em0063_000",  // Dependent Partner
        "A headless ballroom dancer of human height with a big black heart floating above a bare dark stump of "
        "neck. Pinned to the heart by a ring of nails is a crimson-pink mask stamped VI, its eyes shut and its "
        "mouth sagging open. The body is dressed as both partners at once: a man's white tailcoat with cream lapels "
        "and a pink bow, open over a long coral-pink gown fading to peach at the hem, black ooze dripping from its "
        "waist. Black boots, long dark fingers and a slim fencing foil with a bell guard."},
  {"Em0063_001",  // Ardent Dancer
        "A headless ballroom dancer of human height with a big black heart floating above its dark neck stump, a "
        "crimson-pink mask stamped VI nailed to the heart, eyes shut and mouth sagging open. It wears both "
        "partners' clothes: a sky-blue tailcoat with cream lapels and a golden bow, open over a marigold-yellow "
        "gown printed with white flowers, its skirt falling in tiers of lace-edged ruffles, black ooze dripping "
        "from the waist. Black boots, long dark fingers and a gold fencing foil with a bell guard."},
  {"Em0063_002",  // Royal Dancer
        "A headless ballroom dancer of human height with a big black heart floating above its dark neck stump, a "
        "crimson-pink mask stamped VI nailed to the heart, eyes shut and mouth sagging open. It is dressed all in "
        "black for both partners: a black tailcoat with white lapels and a black bow, open over a long black gown, "
        "both sprinkled with tiny gold dots, with gold piping running down the coat-tails and around the hem. Black "
        "boots, long dark fingers and a silver fencing foil with a bell guard."},
  {"Em0063_003",  // ?
        "A headless ballroom dancer of human height whose floating heart is pale icy mint fading to white, not "
        "black like its kin, with a crimson-pink mask stamped VI nailed to it, eyes shut and mouth sagging open. "
        "Its body wears a cream tailcoat with a pink bow, open over a long pastel pink gown with a mint underlayer "
        "that shows at the waist like melting icing, and its boots, hands and neck stump are a pale frosty blue. A "
        "grey-blue fencing foil with a bell guard."},
  {"Em0063_004",  // ?
        "A headless dancer of human height whose floating heart is a dark slate teal, a crimson-pink mask stamped "
        "VI nailed to it, eyes shut and mouth sagging open. Unlike its kin it wears no long gown: a short crimson "
        "jacket with a frilled white cravat and ruffled white cuffs, cinched by a black belt over a short skirt of "
        "white tiered ruffles, splashed with red where the jacket's colour runs into it, and below that long dark "
        "legs in tall black boots. A gold fencing foil with a bell guard."},
  {"Em0071_000",  // Bestial Wheel
        "A lion's head with no body, rolling on a single big black spoked wheel: a great spiky mane of shaggy brown "
        "blades flares around the head, and a short tawny back arcs over the wheel into a long tail streaming out "
        "behind to a tufted brown bulb. Clamped over its face with black studs is a yellow lion mask stamped VII, "
        "its eye slits narrow and closed, and below it a fanged red mouth gapes in a snarl. Long black spikes jut "
        "straight out from the hub on either side like a war chariot's scythes."},
  {"Em0071_001",  // Mach Wheel
        "A lion's head with no body, rolling on a single big black spoked wheel, its spiky mane made of bright "
        "green blades like a crown of jungle leaves. A short tawny back arcs over the wheel into a long tail that "
        "streams out behind to a leafy green tuft. Clamped over its face with black studs is a yellow lion mask "
        "stamped VII, eye slits narrow and closed, a fanged red mouth snarling below it. Dark slate spikes jut out "
        "from a steel hub on either side like a war chariot's scythes."},
  {"Em0071_002",  // Brave Wheel
        "A lion's head with no body, rolling on a single big black wheel whose spokes are painted red, its spiky "
        "mane of orange and red blades flaring around it like a bonfire. A short rust-red back arcs over the wheel "
        "into a long tail that streams out behind to a flame-orange tuft. Clamped over its face with black studs is "
        "a yellow lion mask stamped VII, eye slits narrow and closed, a fanged red mouth snarling below it. Black "
        "spikes jut out from a red-ringed hub on either side like a war chariot's scythes."},
  {"Em0071_003",  // Dancing Beast Wheel
        "A lion's head with no body, rolling on a single wheel with a pale ice-blue rim and polished gold spokes "
        "and hub, its spiky mane made of icy blue-white blades like shards of frost. A short lilac back arcs over "
        "the wheel into a long tail that fades to pale blue and ends in a frosty tuft. Clamped over its face with "
        "silver studs is a yellow lion mask stamped VII, eye slits narrow and closed, a fanged dark mouth snarling "
        "below it. Long gold spikes jut from the hub on either side like a war chariot's scythes."},
  {"Em0072_000",  // Wild Drive
        "A hulking armoured knight fused with a horse, caught mid-gallop: a broad torso leaning forward on four "
        "crooked black horse legs, one pair flung out in front and the other kicked back. Its face is a yellow "
        "knight's mask with a T-shaped eye slit and a small VII, set in a black mesh hood that wraps the neck like "
        "a scarf. It wears grey-silver plate strapped down the chest with tan buckles, a bronze shield on its belly "
        "and round bronze and teal shields at its flanks, and through its shoulders runs a massive grey-green "
        "spiked cudgel."},
  {"Em0072_001",  // Killer Drive
        "A hulking armoured knight fused with a horse, caught mid-gallop: a broad torso leaning forward on four "
        "crooked black horse legs, one pair flung out in front and the other kicked back. Its face is a yellow "
        "knight's mask with a T-shaped eye slit and a small VII, set in a dark green mesh hood. Its armour is navy "
        "lined with bright blue seams, with a faceted steel disc on each shoulder, a gold belly shield and round "
        "gold shields with teal bosses at its flanks. Through its shoulders runs a long pale steel lance, pointed "
        "at both ends."},
  {"Em0072_002",  // Slaughter Drive
        "A hulking armoured knight fused with a horse, caught mid-gallop on four crooked black horse legs, one pair "
        "flung out in front and the other kicked back. Its face is a yellow knight's mask with a T-shaped eye slit "
        "and a small VII, wrapped in a hood of cream-white cloth like a pilgrim's. Its armour is glossy crimson "
        "trimmed in cream, its belly plate purple engraved in gold, and its round shields purple with red rims and "
        "cream bosses. Through its shoulders runs a long golden sword blade with an ornate purple and gold "
        "crossguard."},
  {"Em0072_003",  // Rampage Drive
        "A hulking armoured knight fused with a horse, caught mid-gallop on four crooked horse legs, pale icy mint "
        "rather than black, one pair flung out in front and the other kicked back. Its face is a yellow knight's "
        "mask with a T-shaped eye slit and a small VII, in a pale aqua mesh hood. Its armour shades from blue to "
        "teal with cream trim, a vivid blue belly shield and round shields shimmering blue and teal in gold rims, "
        "and through its shoulders runs a long lance of pale lavender steel, pointed at both ends."},
  {"Em0073_000",  // Wicked Turret
        "A battle tank bigger than a car, low and broad, its hull draped in armour like a heavy pleated skirt: "
        "scalloped charcoal plates, riveted and edged in gold zigzag trim, spreading out over six spoked road "
        "wheels on each side and fraying at the front into ragged fringes. A squat gold-trimmed turret sits on top "
        "with a long black gun, and its rounded roof is a smooth yellow dome with dark eye slits: the Shadow's "
        "mask, lying face up to the sky."},
  {"Em0073_001",  // Scarlet Turret
        "A battle tank bigger than a car, low and broad, its hull draped in armour like a heavy pleated skirt: "
        "scalloped plates of glossy crimson, riveted and edged in silver-white zigzag trim, spreading out over six "
        "dark spoked road wheels on each side and fraying at the front into ragged fringes. A ribbed crimson turret "
        "ringed in cream and silver sits on top with a long black gun, and its rounded roof is a smooth yellow dome "
        "with dark eye slits: the Shadow's mask, lying face up to the sky."},
  {"Em0073_002",  // Wicked Turret
        "A battle tank bigger than a car, low and broad, its hull draped in armour like a heavy pleated skirt: "
        "scalloped plates of deep purple, strapped down with riveted steel bands and edged in silver zigzag trim, "
        "spreading out over six dark spoked road wheels on each side and fraying at the front into ragged fringes. "
        "A ribbed purple turret ringed in steel sits on top with a long black gun, and its rounded roof is a smooth "
        "yellow dome with dark eye slits: the Shadow's mask, lying face up to the sky."},
  {"Em0073_003",  // Hallowed Turret
        "A battle tank bigger than a car, low and broad, its hull draped in armour like a heavy pleated skirt: "
        "scalloped plates of pale cream blushing to sand, riveted and edged in silver zigzag trim, spreading out "
        "over six pale grey spoked road wheels on each side and fraying at the front into ragged fringes. A cream "
        "turret ringed in silver sits on top with a long gun of polished brass, and its rounded roof is a smooth "
        "yellow dome with dark eye slits: the Shadow's mask, lying face up to the sky."},
  {"Em0073_004",  // ?
        "A battle tank bigger than a car, low and broad, its hull draped in armour like a heavy pleated skirt: "
        "scalloped plates painted in woodland camouflage blotches of olive, tan, black and green, with strands of "
        "ivy trailing down over them, spreading out over six spoked road wheels on each side. A ribbed dark green "
        "turret sits on top with a green gun banded in bronze, and its rounded roof is a smooth yellow dome with "
        "dark eye slits: the Shadow's mask, lying face up to the sky, ivy creeping over it too."},
  {"Em0073_005",  // ?
        "A battle tank bigger than a car, low and broad, its hull draped in armour like a heavy pleated skirt: "
        "scalloped plates of navy blue painted across the front and sides with hot-rod flames of yellow and red "
        "licking upward, edged in copper-orange zigzag trim and spreading out over six dark spoked road wheels on "
        "each side. A ribbed navy turret ringed in copper sits on top with a navy gun banded in orange, and its "
        "rounded roof is a smooth yellow dome with dark eye slits: the Shadow's mask, lying face up to the sky."},
  {"Em0081_000",  // Voltaic Youngest Sibling
        "A tall samurai standing straight-backed in white lacquered armour laced with green cord over a black body, "
        "a gold crest of three swirling commas on its breastplate. Its face is a smooth cobalt-blue mask, "
        "expressionless, with the numeral XI and a diamond on its brow, under a white helmet crowned with a gold "
        "blade flanked by two sweeping horns. A navy capelet sits on its shoulders and a long cloak falls behind, "
        "navy outside and blood red within. Arrows stick out of its shoulder guards, and an enormously long, thin "
        "curved sword lies at its feet."},
  {"Em0081_001",  // Blazing Middle Sibling
        "A tall samurai standing straight-backed in red lacquered armour edged with silver over a black body, a "
        "gold three-comma crest on its breastplate. Its face is a smooth cobalt-blue mask with the numeral XI and a "
        "diamond on its brow. In place of a horned crest it wears a towering ribbed red cone with a gold disc on "
        "each side, taller than its head and neck together. A black capelet and long black cloak edged in gold hang "
        "from its shoulders, arrows stick out of its shoulder guards, and an enormously long, thin curved sword "
        "lies at its feet."},
  {"Em0081_002",  // Deadly Eldest Sibling
        "A tall samurai standing straight-backed in dark violet lacquered armour edged with lilac over a black "
        "body, a blood-red three-comma crest on its breastplate. Its face is a smooth cobalt-blue mask with the "
        "numeral XI on its brow and a black patch strapped over one eye, under a dark purple helmet crowned by a "
        "wide silver crescent moon. A plum capelet sits on its shoulders and a long cloak falls behind, purple "
        "outside and sea-teal within. Red-fletched arrows stick out of its shoulder guards, and an enormously long, "
        "thin curved sword lies at its feet."},
  {"Em0081_003",  // Tenjin Musha
        "A tall samurai standing straight-backed in cream and pale gold lacquered armour bound with green cord, "
        "over a body of pale blue-grey, a deep blue three-comma crest on its breastplate. Its face is a smooth "
        "cobalt-blue mask with the numeral XI and a diamond on its brow, under a cream helmet crowned with a gold "
        "ring between two upswept feathered wings. A cream capelet and a long cream cloak drape from its shoulders, "
        "arrows stick out of its shoulder guards, and an enormously long, thin curved sword with a pale gold blade "
        "and a blue-corded hilt lies at its feet."},
  {"Em0082_000",  // Steel Gigas
        "A colossal giant built like a professional wrestler, its glossy black body swollen into slabs of muscle, "
        "its small head sunk low between huge shoulders. Round silver rivets stud its shoulders, belly and thighs, "
        "one low on each pectoral; no nipples are modelled. Its face is a smooth cobalt-blue mask with the numeral "
        "XI on the brow, above a metal frame caging its jaw, and long straight white hair hangs from the back of "
        "its head. It is bare but for silver wrestling briefs with a swirling pattern, covering crotch and "
        "buttocks, silver wristbands and tall silver boots."},
  {"Em0082_001",  // Profligate Gigas
        "A colossal giant built like a professional wrestler, its glossy black body swollen into slabs of muscle, "
        "its small head sunk low between huge shoulders. Bronze rivets stud its shoulders, belly and thighs, one "
        "low on each pectoral; no nipples are modelled. Its face is a smooth cobalt-blue mask with the numeral XI "
        "on the brow, above a metal frame caging its jaw, and long golden-blond hair hangs from the back of its "
        "head. It is bare but for gold wrestling briefs with an orange centre and swirling trim, covering crotch "
        "and buttocks, gold wristbands and tall gold boots."},
  {"Em0082_002",  // Daring Gigas
        "A colossal giant built like a professional wrestler, its glossy black body swollen into slabs of muscle, "
        "its small head sunk between huge shoulders. Rose-pink rivets stud its shoulders, belly and thighs, one low "
        "on each pectoral; no nipples are modelled. Its face is a smooth cobalt-blue mask with the numeral XI on "
        "the brow, above a jaw cage with pink bars, and long hair falls from the back of its head in a rainbow, "
        "violet at the crown through green and yellow to red at the tips. It is bare but for pastel, "
        "rainbow-sheened briefs with a pink centre, covering crotch and buttocks, pale teal wristbands and "
        "mint-green boots."},
  {"Em0082_003",  // Ultimate Gigas
        "A colossal giant built like a professional wrestler, its chalk-white body swollen into slabs of muscle, "
        "its small head sunk between huge shoulders, painted with bold red flame markings like kabuki paint over "
        "its chest, shoulders, back and legs. Grey rivets stud its muscles, one low on each pectoral; no nipples "
        "are modelled. Its face is a smooth cobalt-blue mask with the numeral XI on the brow, above a jaw cage with "
        "red bars, and long straight red hair hangs from the back of its head. It is bare but for black briefs "
        "covering crotch and buttocks, black wristbands and tall black boots."},
  {"Em0082_004",  // ?
        "A colossal giant built like a professional wrestler, its deep purple-black body swollen into slabs of "
        "muscle, its small head sunk between huge shoulders, painted with green flame markings over its chest, "
        "back, arms and calves and studded with green rivets, one low on each pectoral; no nipples are modelled. "
        "Its face is a smooth cobalt-blue mask with the numeral XI on the brow, above a jaw cage, and long straight "
        "bright green hair hangs from the back of its head. Unlike its kin it wears longer green trunks down to "
        "mid-thigh, edged with spiky white bands, with green-banded wristbands and tall green boots; the rest of it "
        "is bare."},
  {"Em0083_000",  // Wild Beast
        "A big sandy-gold lion standing square on all fours, with a thick, shaggy brown mane, a long tail ending in "
        "a brown tuft, and pale, almost white eyes in a heavy face. A black iron collar engraved with patterns "
        "rings its neck under the mane, and chains hang from it, one running down to a huge black iron ball wider "
        "than the lion's head. Set into the back of that ball is the Shadow's face: a smooth cobalt-blue mask, "
        "expressionless, with the numeral XI on its brow."},
  {"Em0083_001",  // Enslaved Beast
        "A big lion standing square on all fours, its body the dark green of weathered bronze, with a thick, shaggy "
        "mane of ashen grey, a long tail ending in a grey tuft, and pale eyes. An engraved black iron collar rings "
        "its neck, and chains hang from it, one running down to a huge black iron ball wider than the lion's head. "
        "Set into the back of that ball is the Shadow's face: a smooth cobalt-blue mask, expressionless, with the "
        "numeral XI on its brow."},
  {"Em0083_002",  // Feral Beast
        "A big lion standing square on all fours, its body dusky purple, with a thick, shaggy mane of pure black, a "
        "long tail ending in a black tuft, and small bright red eyes in a dark face. A bronze-trimmed collar "
        "engraved with patterns rings its neck under the mane, and dark iron chains hang from it, one running down "
        "to a huge black iron ball wider than the lion's head. Set into the back of that ball is the Shadow's face: "
        "a smooth cobalt-blue mask, expressionless, with the numeral XI on its brow."},
  {"Em0083_003",  // Nemean Beast
        "A big white lion standing square on all fours, its body pale grey-white as marble, with a thick, shaggy "
        "mane of olive-gold, a long tail ending in an olive tuft, and bright yellow eyes. A silver collar engraved "
        "with patterns rings its neck, and bright steel chains hang from it, one running down to a huge cracked "
        "grey stone ball wider than the lion's head. Set into the back of that ball is the Shadow's face: a smooth "
        "cobalt-blue mask, expressionless, with the numeral XI on its brow."},
  {"Em0083_004",  // ?
        "A big lion standing square on all fours, its body a rich mustard gold, with a thick, tousled mane streaked "
        "in black and bright yellow like a storm cloud shot with lightning, a long tail ending in a black and "
        "yellow tuft, and bright yellow eyes. An engraved silver collar rings its neck, and steel chains hang from "
        "it, one running down to a huge cracked grey stone ball wider than the lion's head. Set into the back of "
        "that ball is the Shadow's face: a smooth cobalt-blue mask, expressionless, with the numeral XI on its "
        "brow."},
  {"Em0084_000",  // Shadow of the Abyss
        "A monstrous heap of a creature, many times a person's size, squatting low like a giant toad: a black mound "
        "of lumpy, glistening flesh streaked with blood red. Almost its whole front is a gaping mouth, ringed with "
        "rows of blunt red teeth, its ribbed red gullet running back to a dangling red uvula and a fat red tongue "
        "lolling on its lower jaw. A cluster of glossy red bulbous eyes sits along its brow, and stubby clawed feet "
        "with red talons poke out at the sides. Dozens of swords stand thrust into its back."},
  {"Em0091_000",  // Black Raven
        "A large black raven standing upright on the iron handle of a hanging lantern, its ragged wings spread "
        "wide; below its claws hangs a brass-framed lantern with a single white candle inside. It has a heavy "
        "hooked beak held slightly open, a long trailing tail and dusky black feathers that fray at every edge. "
        "Strapped across its breast by thin metal bands is its mask, a rust-orange plate with one round black "
        "eyehole at the centre ringed by grooves, the numeral IX above it and a grille of slits below."},
  {"Em0091_001",  // Will O' Wisp Raven
        "A big black raven standing upright on the handle of a hanging lantern, its heavy hooked beak half open and "
        "its wings spread wide, the long feathers of its back, wings and trailing tail shading from black through "
        "crimson and orange to ragged tips of flame yellow. Below its claws hangs a bronze-framed lantern holding "
        "one white candle. Strapped across its breast with steel bands is its mask, a rust-orange plate with one "
        "round black hole ringed by grooves, the numeral IX above and slits below."},
  {"Em0091_002",  // Ruthless Ice Raven
        "A big black raven standing upright on the handle of a hanging lantern, its heavy hooked beak half open and "
        "its wings spread wide, the long feathers of its back, wings and trailing tail shading from black through "
        "deep violet to jagged tips of icy sky blue, like feathers rimed with frost. Below its claws hangs a grey "
        "steel lantern holding one white candle. Strapped across its breast with steel bands is its mask, a "
        "rust-orange plate with a single round black hole ringed by grooves, the numeral IX above it and slits "
        "below."},
  {"Em0091_003",  // Amenti Raven
        "A raven drained entirely of colour, beak, legs and every feather a pale white, standing upright on the "
        "handle of a hanging lantern with its ragged wings spread wide and its long tail trailing behind. Below its "
        "claws hangs a black iron lantern holding one white candle. The only colour on it is the mask strapped "
        "across its breast with steel bands, a rust-orange plate with a single round black hole ringed by grooves, "
        "the numeral IX above it and slits below."},
  {"Em0092_000",  // Phantom Mage
        "A gaunt phantom floating upright inside a hooded cloak of shabby beige cloth, its hem cut into ragged "
        "points, the back sewn shut down its whole length with a line of big black cross-stitches, like a rag "
        "doll's seam. In the hood's shadow sits a rust-orange mask with a single round black hole, the numeral IX "
        "above and a grille of slits at the chin. A gold chain crosses its ribbed black chest, a brass lantern with "
        "one white candle hangs below, and two long, spindly black legs dangle beneath, tapering to points."},
  {"Em0092_001",  // Phantom Master
        "A gaunt phantom floating upright inside a hooded black cloak lined in dark purple and edged in grey, the "
        "cloak spreading wide from its shoulders like folded bat wings, its hem split into long ragged points that "
        "end in arrowhead barbs. In the hood's shadow sits a rust-orange mask with a single round black hole, the "
        "numeral IX above and a grille of slits at the chin. A silver chain crosses its ribbed black chest, a dark "
        "iron lantern with one white candle hangs below, and two spindly black legs dangle beneath."},
  {"Em0092_002",  // Phantom Lord
        "A gaunt phantom floating upright inside a rich hooded cloak of emerald green, lined in dark wine red and "
        "trimmed with gold braid, its pointed hem hung all round with gold-capped green teardrop gems. In the "
        "hood's shadow sits a rust-orange mask with a single round black hole, the numeral IX above and a grille of "
        "slits at the chin. A gold chain crosses its ribbed black chest, and below it hangs an ornate gold lantern "
        "with curling arms and dangling green gems around one white candle; two spindly black legs dangle beneath."},
  {"Em0092_003",  // Phantom King
        "A gaunt phantom floating upright inside a full, bell-shaped hooded cloak of creamy ivory, edged all round "
        "in soft lavender, its unbroken hem flaring wide and only a little frayed and nicked. In the hood's shadow "
        "sits a rust-orange mask with a single round black hole, the numeral IX above and a grille of slits at the "
        "chin. Its ribbed body and its two long, spindly legs are pale silver-white, a gold chain crosses its "
        "chest, and below hangs a gold lantern with a small pair of feathered wings, one white candle inside."},
  {"Em0092_004",  // ?
        "A gaunt phantom with a dark teal body and long, thin teal arms and legs, wrapped in a plum-purple hood and "
        "short capelet from which long purple stoles hang in strips down to its shins, each embroidered with "
        "twisting gold glyphs. Gold-capped red teardrop gems dangle from the capelet's points. In the hood's shadow "
        "sits a rust-orange mask with a single round black hole, the numeral IX above and a grille of slits at the "
        "chin. A gold chain crosses its chest above an ornate gold lantern set with a red gem."},
  {"Em0093_000",  // Resentful Surveillant
        "A colossal disembodied head resting on the ground, a charcoal face with a heavy brow and a downturned "
        "mouth, two rust-red stripes running from its crown down past its eyes. Its eyes are dark blue orbs ringed "
        "in pale yellow-green, and a long mane of blood-red hair pours from its scalp and spreads across the floor "
        "behind it like a cloak. Three more blue eyeballs float above its head, a black crow perched on each with "
        "wings flung wide. Pinned to the middle of its brow by silver spikes is a small copper-orange mask with one "
        "round hole, marked IX."},
  {"Em0093_001",  // Fate Seeker
        "A colossal disembodied head resting on the ground, a slate-grey face with a heavy brow and a downturned "
        "mouth, two pale grey stripes slanting from its crown past its eyes. Its eyes are glossy magenta orbs with "
        "violet rings, and a long mane of ash-grey hair pours from its scalp and spreads behind it like a dusty "
        "shroud. Three more magenta eyeballs float above its head, a black crow perched on each with wings flung "
        "wide. Pinned to its brow by silver spikes is a small copper-orange mask with one round hole, marked IX."},
  {"Em0093_002",  // Arcanist Decapitator
        "A colossal disembodied head resting on the ground, a charcoal face with a heavy brow and a downturned "
        "mouth, its skin plain and unstriped. Its eyes are bulging cream eyeballs with bright sky-blue irises, "
        "staring wide, and a long mane of straw-blond hair pours from its scalp and spreads across the floor behind "
        "it. Three more cream eyeballs with blue irises float above its head, a black crow perched on each with "
        "wings flung wide. Pinned to its brow by silver spikes is a small copper-orange mask with one round hole, "
        "marked IX."},
  {"Em0093_003",  // Appropriating Noble
        "A colossal disembodied head resting on the ground, its face and long, spreading mane both a pale lilac "
        "white, the brow heavy and the mouth downturned. From its eyes, black orbs with blood-red centres, two "
        "thick streaks of dark red run down its cheeks to the jaw like tears of blood. Three more black eyeballs "
        "with red centres float above its head, each with a white crow perched on top, wings flung wide. Pinned to "
        "its brow by silver spikes is a small copper-orange mask with one round hole, marked IX."},
  {"Em0101_000",  // Bronze Dice
        "A single giant die, a heavy cube with thick, bevelled charcoal-black edges framing dark grey faces. On one "
        "face is bolted its mask, a glossy green oval held by six silver pins: two black spiral eyes stacked one "
        "above the other, a small X scratched beside them and a wide black crescent grin. A side face shows two "
        "bright green pips joined by a green line, and the face behind the mask carries a gold skull and "
        "crossbones."},
  {"Em0101_001",  // Iron Dice
        "A single giant die, a heavy cube with thick, bevelled blood-red edges framing dark grey faces, some of "
        "them sculpted into shallow four-sided pyramids. On one face is bolted its mask, a glossy green oval held "
        "by six silver pins: two black spiral eyes stacked one above the other, a small X beside them and a wide "
        "black crescent grin. A side face shows two hot-pink pips joined by a pink line, and the face behind the "
        "mask carries a pale aqua skull and crossbones."},
  {"Em0102_000",  // Silver Dice
        "A pair of giant dice hovering side by side with a gap between them, each a heavy cube with thick, bevelled "
        "brassy olive-gold edges framing dark grey faces. Each wears the same mask bolted to its front, a glossy "
        "green oval held by silver pins: two black spiral eyes stacked one above the other, a small X beside them "
        "and a wide black crescent grin. Their side faces show two deep blue pips joined by a blue line, and their "
        "backs each carry a silver skull and crossbones."},
  {"Em0102_001",  // Platinum Dice
        "A pair of giant dice hovering side by side with a gap between them, each a heavy cube of pale icy "
        "blue-grey, edges and faces alike, polished like frosted glass. Each wears the same mask bolted to its "
        "front, a glossy green oval held by silver pins: two black spiral eyes stacked one above the other, a small "
        "X beside them and a wide black crescent grin. Their side faces show two deep blue pips joined by a blue "
        "line, and their backs each carry a glossy black skull and crossbones."},
  {"Em0103_000",  // Terror Dice
        "A single giant die with bevelled charcoal-black edges and dark grey faces, run through its middle by a "
        "huge, razor-thin black disc that circles it like a planet's ring, several times wider than the die and "
        "sharp all round. On its front is bolted its mask, a glossy green oval held by silver pins, with two black "
        "spiral eyes, a small X and a wide black crescent grin, the blade cutting straight across it. A side face "
        "shows two green pips joined by a line, the back a gold skull and crossbones."},
  {"Em0103_001",  // Curse Dice
        "A single giant die with bevelled blood-red edges and dark grey faces sculpted into shallow pyramids, run "
        "through its middle by a huge, razor-thin crimson disc that circles it like a planet's ring, several times "
        "wider than the die and sharp at every edge. On its front is bolted its mask, a glossy green oval held by "
        "silver pins, with two black spiral eyes, a small X and a wide black crescent grin, the blade slicing "
        "across it. A side face shows two hot-pink pips joined by a line, the back a pale aqua skull and "
        "crossbones."},
  {"Em0104_000",  // Death Dice
        "Two giant dice hanging one above the other with a wide gap between them, each a cube with bevelled brassy "
        "olive-gold edges and dark grey faces. Through the gap runs a huge, razor-thin olive-gold disc, many times "
        "wider than the dice, like a planet's ring. Each die wears the same mask on its front, a glossy green oval "
        "held by silver pins, with two black spiral eyes, a small X and a wide black crescent grin. Their sides "
        "show two deep blue pips joined by a line, their backs silver skulls and crossbones."},
  {"Em0104_001",  // Reckoning Dice
        "Two giant dice hanging one above the other with a wide gap between them, each a cube of pale icy "
        "blue-grey, polished like frosted glass. Through the gap runs a huge, razor-thin disc of the same frosty "
        "blue, many times wider than the dice, like a planet's ring. Each die wears the same mask on its front, a "
        "glossy green oval held by silver pins, with two black spiral eyes, a small X and a wide black crescent "
        "grin. Their sides show two deep blue pips joined by a line, their backs glossy black skulls and "
        "crossbones."},
  {"Em0105_000",  // Flowing Sand
        "A tall, gangly hourglass that walks: its body is two swollen bulbs of pale lavender glass pinched to a "
        "narrow waist, bound by cream-white metal straps studded with plum rivets. Long, thin charcoal-black arms "
        "hang from the top bulb down to the lower bulb, and two spindly black legs carry the lower one, so it "
        "stands like a stooped, headless man. Its mask, a shallow green dome with black markings, sits pinned on "
        "its crown, face to the sky. Round its waist turns a wide, flat olive-gold ring engraved with lettering and "
        "fringed with feather-like blades."},
  {"Em0105_001",  // Ochlocratic Sand
        "A tall, gangly hourglass that walks: its body is two swollen bulbs of rose-red glass pinched to a narrow "
        "waist, bound by cream metal straps studded with plum rivets. Long, thin charcoal-black arms hang from the "
        "top bulb down to the lower bulb, and two spindly black legs carry the lower one, so it stands like a "
        "stooped, headless man. Its mask, a shallow green dome with black markings, sits pinned on its crown, face "
        "to the sky. Round its waist turns a wide, flat magenta ring engraved with lettering and fringed with olive "
        "and pink feather-like blades."},
  {"Em0105_002",  // Rampaging Sand
        "A tall, gangly hourglass that walks: its body is two swollen bulbs of deep cobalt-blue glass pinched to a "
        "narrow waist, bound by slate-grey straps studded with gold rivets. Long, thin charcoal-black arms hang "
        "from the top bulb down to the lower bulb, and two spindly black legs carry the lower one, so it stands "
        "like a stooped, headless man. Its mask, a shallow green dome with black markings, sits pinned on its "
        "crown, face to the sky. Round its waist turns a wide, flat navy ring inscribed in gold and fringed with "
        "dark feather-like blades."},
  {"Em0105_003",  // Eternal Sand
        "A tall, gangly hourglass that walks: its body is two swollen bulbs of pearly silver-white glass pinched to "
        "a narrow waist, bound by pale tan straps studded with grey rivets. Unlike its dark-limbed kin, its long, "
        "thin arms and spindly legs are ivory cream, the arms hanging from the top bulb down to the lower bulb, so "
        "it stands like a stooped, headless man of bone. Its mask, a shallow green dome with black markings, sits "
        "pinned on its crown. Round its waist turns a wide, flat cream ring engraved with lettering and fringed "
        "with pale feather-like blades."},
  {"Em0111_000",  // Cruel Greatsword
        "A giant arm of rough brown and tan masonry rising straight out of a dark earthen mound, its stone hand "
        "lifted high, fingers together, the flat of the hand turned sideways, a carved teal band around the wrist. "
        "Standing upright before it, hilt down and point to the sky, floats a huge sword: a broad steel blade, a "
        "carved bronze-brown crossguard and grip, a pale lavender gem in the pommel near the ground. On the guard "
        "sits its mask, a grey-green shield bearing a bold black cross and the numeral VIII."},
  {"Em0111_001",  // Conviction Sword
        "A giant arm of rough blue-grey masonry rising straight out of a black earthen mound, its stone hand lifted "
        "high, fingers together, the flat of the hand turned sideways, a carved gold band around the wrist. "
        "Standing upright before it, hilt down and point to the sky, floats a huge sword: a broad, icy pale-blue "
        "blade, a black crossguard and grip, a magenta gem in the pommel near the ground. On the guard sits its "
        "mask, a grey-green shield bearing a bold black cross and the numeral VIII."},
  {"Em0111_002",  // Judgment Sword
        "A giant arm of rough, mossy green masonry rising straight out of a dark green earthen mound, its stone "
        "hand lifted high, fingers together, the flat of the hand turned sideways, a carved bronze band around the "
        "wrist. Standing upright before it, hilt down and point to the sky, floats a huge sword: a broad, bright "
        "sky-blue blade, a carved olive-gold crossguard and grip, a magenta gem in the pommel near the ground. On "
        "the guard sits its mask, a grey-green shield bearing a bold black cross and the numeral VIII."},
  {"Em0111_003",  // Doom Sword
        "A giant arm of pale grey, faintly lilac masonry rising straight out of a slate-grey mound, its stone hand "
        "lifted high, fingers together, the flat of the hand turned sideways, a carved teal band around the wrist. "
        "Standing upright before it, hilt down and point to the sky, floats a huge sword: a broad, gleaming "
        "silver-blue blade, a black crossguard and grip, a magenta gem in the pommel near the ground. On the guard "
        "sits its mask, a pale shield bearing a bold black cross and the numeral VIII."},
  {"Em0112_000",  // Heat Balance
        "A towering black iron cross, its foot sharpened to a stake, hung as a giant pair of scales: from each arm "
        "a chain carries a shallow pan, the left one fiery red, the right one sky blue, hanging level and evenly "
        "balanced. Behind the cross turns a spoked wheel split down the middle, its left half bright red and its "
        "right half blue, black thorns jutting from its rim. At the crossing sits its mask, a grey-green shield "
        "bearing a bold black cross and the numeral VIII, pinned by silver studs."},
  {"Em0112_001",  // Sky Balance
        "A towering black iron cross, its foot sharpened to a stake, hung as scales whose pans do not match: on the "
        "left a violet chain carries a deep, pointed cone of purple and blue ribs, and on the right a green chain "
        "carries a stepped green bowl fading to yellow at its base. Behind the cross turns a spoked wheel split "
        "down the middle, violet on the left and green on the right, black thorns jutting from its rim. At the "
        "crossing sits its mask, a grey-green shield bearing a bold black cross and the numeral VIII."},
  {"Em0112_002",  // World Balance
        "A towering black iron cross inlaid with thin gold lines, its foot sharpened to a stake, hung as a giant "
        "pair of golden scales, a shallow gold pan swinging on a gold chain from each arm. Behind it turns a grand "
        "double wheel of gold, an inner ring and a wider outer ring joined by spokes, its rim set all round with "
        "silver spearheads. At the crossing sits its mask, a grey-green shield bearing a bold black cross and the "
        "numeral VIII, pinned by silver studs."},
  {"Em0112_003",  // Light Balance
        "A towering cross that shimmers in pastel iridescence, pale aqua, soft lilac and buttery yellow, warming to "
        "coral at the stake of its sharpened foot. From its arms hangs a pair of scales, a shallow silvery-blue pan "
        "on a silver chain at each side. Behind it turns a golden wheel with copper rivets, long golden spikes "
        "radiating from its rim like the rays of a sun. At the crossing sits its mask, a grey-green shield bearing "
        "a bold black cross and the numeral VIII."},
  {"Em0113_000",  // Order Giant
        "A towering giant built like a crumbling castle keep, its body and huge, blocky arms all stacked courses of "
        "weathered tan and brown stone, its shoulders square turrets either side of a small broken tower for a "
        "head. Below the waist the stone darkens to black over two short, thick legs. Sunk in that tower is a tiny "
        "pale green shield mask marked with a black cross, ringed by a half-wheel of iron spikes. Down its front "
        "hangs an enormous broadsword, point down, its carved copper-brown guard on its chest and its grip rising "
        "above its head, and near the point dangles a small black cross carrying golden scales."},
  {"Em0113_001",  // Merciless Judge
        "A towering giant built like a castle keep of blue-violet bricks with teal mortar, its body and huge, "
        "blocky arms all masonry, its shoulders square turrets either side of a small broken tower for a head. "
        "Below the waist the bricks darken to black over two short, thick legs. Sunk in that tower is a tiny pale "
        "shield mask marked with a black cross, framed by a gold crescent collar bristling with blue spikes. Down "
        "its front hangs an enormous broadsword, point down, its blade blue and its teal hilt rising above its head "
        "to a magenta gem, and near the point dangles a small cross carrying golden scales."},
  {"Em0113_002",  // ?
        "A towering giant built like a castle keep overgrown with moss, its body and huge arms grey stone thick "
        "with bright green, its shoulders square turrets either side of a small broken tower for a head. Below the "
        "waist the stone darkens to black over two short, thick legs. Sunk in that tower is a tiny pale shield mask "
        "marked with a black cross, framed by a carved wheel of pale silver set with short spikes. Down its front "
        "hangs an enormous steel broadsword, point down, its olive-gold hilt rising above its head to a purple gem, "
        "and near the point dangles a small cross carrying golden scales."},
  {"Em0113_003",  // Void Giant
        "A towering giant built like a frost-pale castle keep of white and soft lavender bricks, its body and huge, "
        "blocky arms all masonry, its shoulders square turrets either side of a small broken tower for a head. "
        "Below the waist the bricks darken to black over two short, thick legs. Sunk in that tower is a tiny pale "
        "shield mask marked with a black cross, framed by gold spikes, one shooting straight up. Down its front "
        "hangs an enormous broadsword, point down, its pale teal hilt rising above its head to a magenta gem, and "
        "near the point dangles a small silvery cross carrying pale scales."},
  {"Em0113_004",  // ?
        "A towering giant built like a castle keep of orange and black bricks with bright yellow seams between "
        "them, its shoulders square turrets either side of a small broken tower for a head. Below the waist the "
        "bricks darken to black over two short, thick legs. Sunk in that tower is a tiny pale shield mask marked "
        "with a black cross in a gold crescent of spikes. Down its front hangs an enormous broadsword, point down, "
        "its blade orange, its grey iron hilt rising above its head to an amber gem, and near the point dangles a "
        "small dark cross carrying golden scales."},
  {"Em0121_000",  // Deviant Convict
        "A hulking bull-man of black muscle, hunched with its knees bent and its chin lifted, swollen thighs "
        "tapering into backward-jointed legs and hooves. A shaggy mane of sandy blond hair pours over its shoulders "
        "and back, and a bib of brown fur covers its chest and belly, narrowing to a point between its thighs; it "
        "wears nothing else, its bare buttocks and groin smooth. Short cream horns curl up from its head, and its "
        "face is a smooth grey-blue mask of a sleeping face, eyes shut, the numeral XII over the mouth. A silver "
        "collar rings its neck, chains running from it to cuffs on both wrists."},
  {"Em0121_001",  // Minotaur III
        "A hulking bull-man of black muscle, hunched with its knees bent and its chin lifted, swollen thighs "
        "tapering into backward-jointed legs and hooves. A long mane of vivid violet hair falls over its shoulders "
        "above a bib of shaggy purple fur, narrowing to a point between its thighs; it wears nothing else, its bare "
        "buttocks and groin smooth. Two tall tawny-gold horns, studded with rivets, sweep high above its head. Its "
        "face is a smooth grey-blue mask of a sleeping face, eyes shut, the numeral XII over the mouth. A black "
        "iron collar and black chains bind its neck and wrists."},
  {"Em0121_002",  // Minotaur II
        "A hulking bull-man of black muscle, hunched with its knees bent and its chin lifted, swollen thighs "
        "tapering into backward-jointed legs and hooves. Its long mane flares red, orange and yellow like a blaze, "
        "over a bib of crimson fur narrowing to a point between its thighs; it wears nothing else, its bare "
        "buttocks and groin smooth. Its horns, banded deep red and gold, are swagged with strings of gold beads. "
        "Its face is a smooth grey-blue mask of a sleeping face, eyes shut, the numeral XII over the mouth. Gold "
        "chains bind its neck and wrists, and a red and gold beaded collar-piece hangs across its upper chest."},
  {"Em0121_003",  // Minotaur Nulla
        "A hulking bull-man drained of all colour, ashen grey from its hunched back and massive arms down to "
        "backward-jointed legs ending in hooves. A long white mane spills over its shoulders and down its back, and "
        "shaggy white fur covers its chest and belly, narrowing to a point between its thighs; it wears nothing "
        "else, its bare buttocks and groin smooth. Two tall pale horns curve up from its skull. Its face is a "
        "smooth grey-blue mask of a sleeping face, eyes shut and brow creased, the numeral XII over the mouth. "
        "Silver chains run from a pale collar at its neck to cuffs at both wrists."},
  {"Em0121_004",  // ?
        "A hulking bull-man of navy-black muscle, hunched, its backward-jointed legs ending in hooves. A long "
        "sky-blue mane falls over its shoulders and back above a bib of shaggy blue fur, narrowing to a point "
        "between its thighs; it wears nothing else, its bare buttocks and groin smooth. Two great horns banded red "
        "and black curve up, with a third, smaller horn jutting from its brow. Its face is a smooth grey-blue mask "
        "of a sleeping face, eyes shut, the numeral XII over the mouth. A red collar holds a breastplate of silver "
        "discs fringed with red beads, and red chains run from it to its wrist cuffs."},
  {"Em0122_000",  // Jotun of Power
        "A hugely fat giant with dark charcoal skin, a vast round belly and four thick arms, perched astride a "
        "child's rocking horse far too small for him, of weathered grey planks riveted together, with a jagged mane "
        "and long curved rockers. His small bald head wears a pale grey-blue mask of a sleeping face, brow "
        "furrowed, the numeral XII over the mouth. Purple-blue leather straps truss his throat, belly, wrists, "
        "thighs and ankles, and a strap runs down between his legs; otherwise he is naked, his buttocks bare. Two "
        "fists push out of his chest, each clamped in a heavy ring, linked by a sagging silver chain."},
  {"Em0122_001",  // Jotun of Blood
        "A hugely fat giant with dark charcoal skin, a vast round belly and four thick arms, perched astride a "
        "rocking horse far too small for him, its body of salmon-pink planks riveted together, with long pink "
        "rockers. His small bald head wears a pale grey-blue mask of a sleeping face, brow furrowed, the numeral "
        "XII over the mouth. Olive-green straps studded with orange truss his neck, wrists, thighs and ankles, a "
        "maroon band circles his belly, and a strap runs down between his legs; otherwise he is naked, his buttocks "
        "bare. Two fists push out of his chest, each clamped in a heavy ring, linked by a sagging blood-red chain."},
  {"Em0122_002",  // Jotun of Evil
        "A hugely fat giant with dark olive-drab skin, a vast round belly and four thick arms, perched astride a "
        "rocking horse far too small for him, of gunmetal plates painted with staring gold and white eyes, with a "
        "mane of steel spikes. His small bald head wears a pale grey-blue mask of a sleeping face, brow furrowed, "
        "the numeral XII over the mouth. Gold bands bristling with spikes truss his neck, wrists, thighs and "
        "ankles, and a strap runs down between his legs; otherwise he is naked, his buttocks bare. Two fists push "
        "out of his chest, each clamped in a heavy ring, linked by a sagging gold chain."},
  {"Em0122_003",  // Genocidal Mercenary
        "A hugely fat giant with ghostly white skin, a vast round belly and four thick arms, perched astride a "
        "rocking horse far too small for him, of pale mint-green, pearly plates with long curved rockers. His small "
        "bald head wears a darker grey mask of a sleeping face, brow furrowed, the numeral XII over the mouth. Dull "
        "teal straps truss his neck, belly, wrists, thighs and ankles, and a strap runs down between his legs; "
        "otherwise he is naked, his buttocks bare. Two fists push out of his chest, each clamped in a heavy ring, "
        "linked by a sagging blood-red chain, the only warm colour on him."},
  {"Em0123_000",  // Mighty Cyclops
        "A muscular man with dark grey skin hung upside down at the centre of a great steel wheel taller than a "
        "person, bare but for black briefs and a silver harness of straps and rings across his chest. His booted "
        "ankles are clamped together and chained to the top of the rim, his arms bound behind his back. His head, "
        "at the bottom, is one huge blue eye, a small grey mask of a sleeping face set at its centre like a pupil. "
        "The wheel is a heavy ring of bolts and dark slots edged all round with spikes, eight barred spokes behind "
        "him."},
  {"Em0123_001",  // Mad Cyclops
        "A muscular man with charcoal skin hung upside down against a great round disc taller than a person, bare "
        "but for black briefs, black boots and a brass harness across his chest. His ankles are clamped in a brass "
        "cuff and chained to the top, his arms bound behind his back. His head, at the bottom, is one huge yellow "
        "eye, a small grey sleeping mask at its centre like a pupil. The disc is deep violet painted with red "
        "flame-shaped petals around round black eyes, in a black rim of red panels and brass bolts ringed by violet "
        "studs, brass chains looping down."},
  {"Em0123_002",  // Fierce Cyclops
        "A muscular man with charcoal skin hung upside down against a great round disc taller than a person, bare "
        "but for black briefs, black boots and a steel harness across his chest. His ankles are clamped in a steel "
        "cuff and chained to the top, his arms bound behind his back. His head, at the bottom, is one huge red eye, "
        "a small grey sleeping mask at its centre like a pupil. The disc is a shallow bowl of mustard gold etched "
        "with radiating lines, framed in a thick black rim pierced with slots and edged with silver spikes, silver "
        "chains looping down."},
  {"Em0123_003",  // Chaos Cyclops
        "A muscular man with chalk-white skin hung upside down against a great round disc taller than a person, "
        "bare but for black leather: a strapped harness across his chest and tight black briefs. His ankles are "
        "clamped in a black cuff and chained to the top, his arms bound behind his back. His head, at the bottom, "
        "is one huge red eye, a small grey sleeping mask at its centre like a pupil. The disc is deep crimson "
        "shaggy fur in a silver rim edged with golden spikes, pale gold chains looping down."},
  {"Em0123_004",  // ?
        "A muscular man with dark plum-purple skin hung upside down at the centre of a great wheel taller than a "
        "person, bare but for black briefs, black boots and a cobalt harness across his chest. His ankles are "
        "clamped in a cobalt-blue cuff and chained to the top of the rim, his arms bound behind his back. His head, "
        "at the bottom, is one huge red eye, a small grey sleeping mask at its centre like a pupil. The wheel is a "
        "broad ring of icy, mottled sky-blue metal edged all round with blue spikes, eight barred spokes behind "
        "him, cobalt chains looping down its sides."},
  {"Em0123_005",  // ?
        "A muscular man with dark purple skin hung upside down against a great round disc taller than a person, "
        "bare but for black briefs, black boots and a red harness across his chest. His ankles are clamped in a red "
        "cuff and chained to the top, his arms bound behind his back. His head, at the bottom, is one huge "
        "teal-green eye, a small grey sleeping mask at its centre like a pupil. The disc is a bowl of glossy mint "
        "green warming to amber at its edge, in a bright green rim edged with red and green spikes, red chains "
        "looping down."},
  {"Em0131_000",  // The Reaper
        "A tall, gaunt figure in a long double-breasted coat of black and crimson with brass buttons, its collar, "
        "sleeves and skirts torn into ragged tatters that trail around it in place of legs, all spattered with "
        "blood. Its head is a pale hood soaked red, one bulging, bloodshot eye staring out of one side, a rope "
        "cinched around its neck like a noose. Long chains cross its chest and loop over its shoulders. Its arms "
        "hang at its sides, each gloved hand gripping a revolver whose very long silver barrel reaches nearly to "
        "the floor."},
  {"Em0511_000",  // Priestess
        "A woman split down the middle, half jet black, half bone white, seated with her legs flung wide apart. A "
        "sheer pale blue skirt edged with white lace, clasped low on her hips with gold, drapes over her crotch. "
        "Above it she is bare: small breasts with no nipples, a B on the black one and a J on the white, ribs "
        "showing on the white side. A magenta mask with pointed wings hides her eyes above dark lips, a corkscrew "
        "ringlet at each cheek. Behind her head burst two vast fans of printed paper strips tipped in red, white on "
        "her black side, black on her white."},
  {"Em0521_000",  // Empress
        "A figure built around a huge riveted globe of dark slate-green metal, closed with gold latches and a gold "
        "medallion like a jewel box, framed by puffed teal silk sleeves and bloomers, spindly black legs ending in "
        "red high heels. From it rises a very long black neck ringed with gold and hung with amethysts, a vast fan "
        "of cream, feather-like scallops dotted with gold stars spreading behind it like a peacock's tail. Her face "
        "is a cream crown-shaped mask, eyes closed, marked III. Thin black arms trail a sheer aqua veil, and she "
        "carries a gold-headed sceptre."},
  {"Em0522_000",  // Emperor
        "A stiff, towering figure shaped like a walking shield: his body is one long rounded plate of teal-green "
        "studded with brass rosettes and emblazoned with a bold red cross, a small round red face with shut eyes at "
        "its foot. His head is a spiky purple crown-mask marked IV. His shoulders swell into ribbed teal puffs "
        "capped with brass and fringed with white tassels, a scarlet cape hangs behind, and long sleeves fall to "
        "white fur cuffs and black clawed hands, one gripping a long blue sword held low. Thin black legs end in "
        "curled, pointed shoes."},
  {"Em0531_000",  // Hierophant
        "A figure dressed like a pope, on a throne that walks: a round white body in a red capelet and striped cyan "
        "breeches, its face a small blue mask marked V, mouth gaping, in a black hood. A red banner of crossed keys "
        "hangs before the gilded throne, standing on four women's legs in black fishnets and red heels. From its "
        "back rises a headless white porcelain woman, her huge round breasts smooth, no nipples, her bare buttocks "
        "filling a cut-out in the throne's back. A golden branch set with red jewels grows from her neck. Two white "
        "crosses stand before it, one splashed black, one bearing a red rose."},
  {"Em0532_000",  // Lovers
        "A giant heart of translucent red glass, caged in riveted brass bands like a corset of armour, spikes "
        "bristling along its top. Thick branching limbs spread from its sides like bare antlers or wings, shading "
        "from blood red to violet, and long drips run from heart and limbs. A column of small pink hearts runs down "
        "its front. On top, on a short black neck, sits a tiny pink mask with a drooping face, VI on its brow. "
        "Inside it, dim through the glass, drift the signs of woman and man."},
  {"Em0541_000",  // Chariot
        "A battered old tank standing high on four walking legs, each one a full caterpillar track looped around "
        "toothed wheels, so the hull rides off the ground like a beast on stilts. It is painted in mottled desert "
        "camouflage of sand, brown and moss green. Its boxy turret has a wide square hatch in front where a gun "
        "should be, a staring red-rimmed eye painted on each side. Round headlamps flank the hull, and across its "
        "front runs a wide grinning mouth of red lips and white teeth."},
  {"Em0542_000",  // Justice
        "A small, stubby knight hovering on wings, doll-like in plain steel armour, a red sash across its chest and "
        "a red belt at its waist. Its round great helm is cut by a black cross-shaped visor, two yellow eyes "
        "glinting behind it, VIII on the brow. Two big grey wings of riveted metal feathers fan from its back, and "
        "behind its head stands a gold disc of pleated rays embossed with scales and a cross, like a halo. A short "
        "sword hangs point-down beneath its feet. Apart from it floats a long camouflage-painted cannon barrel with "
        "a boxy breech."},
  {"Em0543_000",  // Tank-Form Shadow
        "A tank and a knight joined into one machine: a camouflaged war machine of sand, brown and moss green "
        "standing high on four legs that are each a looping caterpillar track, a long cannon now jutting from its "
        "boxy turret. Staring red-rimmed eyes are painted on the turret's sides and a wide grin of red lips and "
        "white teeth across the hull. Slung underneath between the tracks hangs the little steel knight, "
        "cross-visored helm, red sash and short sword pointing down, grey wings of metal feathers spread wide and a "
        "gold sunburst disc behind its head."},
  {"Em0551_000",  // Hermit
        "A hunched, towering beast of wire standing on four legs that are nothing but thick bundles of cables, red, "
        "blue, green, black and yellow, trailing loose across the ground. Brass collars gather each bundle, and "
        "above them the legs turn to dark scaly flesh arching into a black back traced with red circuit lines. "
        "Three black cylinders like old valves, printed with white lettering, jut from its shoulders. Its head "
        "hangs low in front, buried in a huge spiky mane of pale blue-grey spines, its face a small orange mask "
        "with one round black hole at its centre, like a single eye, the numeral IX above it."},
  {"Em0561_000",  // Fortune
        "A little brass mechanical beast crouched like a sphinx near the hub of an enormous flat bronze wheel, many "
        "times its size. Its scrolled golden body is riveted with gears and glass portholes, a grey dome rides on "
        "its back with a ribbed brass fan behind, and a long dark chain ending in a small spiked ball trails out "
        "like a tail. Its face is a green mask marked X, two red ringed eyes over a wide black grin, framed by a "
        "striped pharaoh's headdress. Across the disc beside it lies a long black block tapering to a needle-sharp "
        "silver point, the wheel's pointer."},
  {"Em0562_000",  // Strength
        "A tall, slender lady floating upright in a long cream gown that flares into a wide cone and ends in a "
        "point where her feet should be, with puffed white sleeves and a pink trim at the neckline. Her skin is jet "
        "black, long ash-blonde hair falls down her back, and her face is a smooth cobalt-blue mask with hollow, "
        "heavy-lidded eyes and the numeral XI on its brow. One dark hand holds a single red rose. A great bouquet "
        "of roses, lilies and sunflowers tangled with vines swallows the lower gown. A pink ribbon swirls over her "
        "head like a halo, and spear-tipped iron railings run before her."},
  {"Em0571_000",  // Hanged Man
        "A massive grey-green brute strung face down beneath a steel girder like a carcass on a crane, his muscular "
        "body slung level from hooks and straps, his arms stretched straight out to either side so that he hangs as "
        "a cross, cuffed at wrists and ankles, with black hands and bare feet. Over his head sits a lavender-grey "
        "mask of a sleeping face worn upside down, eyes shut, the numeral XII upright on its brow, above a black, "
        "glassy face plate ringed in teal, like a diver's mask. Above, chains run up to two long brass beams "
        "stacked one over the other, each sprouting ragged sky-blue wings of jagged feathers."},
  {"Em0572_000",  // Statue
        "A life-size statue of a woman carved in pale grey stone, standing on a low plinth. A long veil covers her "
        "head and falls over her shoulders and down her back in heavy folds to the plinth, over a plain, "
        "high-waisted gown with a draped neckline. Her head bows slightly, her eyes are lowered, her lips closed, "
        "and her hands are pressed together in prayer before her chest."},
  {"Em0581_000",  // Nyx Avatar
        "A dark figure borne on two pairs of vast black feathered wings, wider than a house, their undersides "
        "veined with glowing electric-blue lines like cracks of lightning. At their centre is a slender, humanlike "
        "body: a pale, gaunt face as still as a mask, hollow-eyed and set in the faintest smile, framed by spiky "
        "black hair, under a tall flat-crowned black hat with a gold band. Its fitted coat of black and gunmetal "
        "armour glows with the same blue veins, long blade-like panels hanging to a point in place of legs. One "
        "clawed hand holds a long, slim silver sword with a gold hilt."},
  {"Em0581_000_Death",  // Nyx Avatar after the last Arcana Shift, same model with changed wings
        "A towering figure spreads four black feathered wings. Crimson lines branch across the feathers, forming "
        "rows of glowing red eyes. The lines turn blue where the wings meet its narrow waist. Spikes of black "
        "hair frame a pale face with hollow black eyes and a fixed smile. A tall black hat flares out above it, "
        "banded in gold. Long blades of black armour hang in place of legs. Pink sparks stream from the sword "
        "in its right hand."},
  {"Em0582_000",  // Nyx Core
        "A huge golden egg hangs high above you. Swirls of light curl across its shell on either side of a "
        "bright zigzag seam. Translucent white ribbons crisscross beneath the egg and fan out around it. "
        "They stretch into long, thin arms bent at sharp angles. At the tip of each arm a blue-white hand "
        "reaches out, its bony fingers spread wide."},
  {"Em0601_000",  // ?
        "A gaunt, two-headed beast with a skull at each end of its body and no front or back. Each head is a long "
        "tan bone skull with a grin of jagged teeth and two bright red bead eyes, crowned with long horns that "
        "sweep back like scythe blades. Between them stretches a hunched, heavily muscled body of sooty black-brown "
        "flesh, hung with dripping, shredded strands like wet rags, held up on four long, thin limbs that end in "
        "spindly clawed hands. It wears no mask."},
  {"Human_Astrea358",  // 358
        "A lean, athletic teenage boy standing light on his feet, fists raised in front of his chest. His short "
        "silver-grey hair is spiky, his grey eyes steady under straight brows, a white plaster stuck above one "
        "eyebrow. A red knitted sweater vest with small buttons covers a white long-sleeved shirt, a thin black "
        "ribbon tie at the collar, and a black holster harness crosses his shoulders, a holster under one arm. "
        "Black fingerless gloves end in rings of steel spikes over his knuckles. His dark trousers are belted, with "
        "a small case clipped at the hip."},
  {"Human_Chidori",  // Chidori
        "A pale young woman. Very long red hair with blunt bangs falls to her waist, the locks at each side laced "
        "with criss-crossed white ribbons, under a frilly white headdress pierced by a long silver dagger-shaped "
        "pin. A frilled white choker circles her neck above a square neckline. Her long white dress has a "
        "diamond-quilted bodice edged in jagged lace, long bell sleeves of the same quilting with ragged lace hems, "
        "and a two-tiered skirt with ruffled hems to her calves. White stockings lead down to chunky white platform "
        "shoes with dark soles and studded dark ankle cuffs. A long dark chain hangs from one hand to the floor."},
  {"Human_Elizabeth",  // Elizabeth
        "A slender young woman with pale skin. Her short silver bob with straight blunt bangs frames bright yellow "
        "eyes under a small blue cap. She wears a sleeveless, high-collared dress, bright blue down its front and "
        "dark navy at the sides, set with large round buttons ringed in blue around dark centres like targets. Her "
        "arms are bare from the shoulders to long blue gloves that reach past her elbows, and tall, glossy blue "
        "boots rise over dark stockings. In one gloved hand she holds a thick book bound in gold and brown."},
  {"Human_Astrea510",  // 510-517
        "A teenage boy drained of colour, every part of him the same dusky grey as if cut from shadow, standing at "
        "ease with a long straight sword hanging from one hand, its point near the ground. Soft dark hair falls in "
        "a long fringe across one side of his face, and his one visible eye glows red. He wears a school blazer "
        "hanging open over a shirt and thin ribbon tie, a thin cord hanging round his neck, an armband with "
        "lettering on one sleeve, gloves, a holster belt at his hip and narrow trousers."},
  {"Human_Jin",  // Jin
        "A lean young man. His jaw-length dark blue hair is cut in a bob, its fringe swept across one side of his "
        "face, behind narrow glasses with orange-tinted lenses. He's zipped into a bright green jacket with a tall "
        "collar hiding his chin, crossed by black harness straps at the chest and black bands round the upper arms, "
        "over baggy dark navy trousers and dark trainers. He carries a chunky attache case of ribbed silver metal."},
  {"Human_Astrea360",  // 360
        "A lanky teenage boy in a swordsman's stance, a big two-handed sword raised in both hands, its long "
        "black-wrapped grip and steel cross-guard high beside his head. A slate-blue baseball cap with a white "
        "emblem sits forward on his close-cropped dark hair, and a scruffy goatee marks his grinning chin. His "
        "blue-grey shirt has its collar turned up and its sleeves pushed back, a red armband with black lettering "
        "and stripes on one arm. A white leather strap crosses his chest to the scabbard on his back, a black "
        "jacket is knotted round his waist over dark trousers with buckled white thigh straps, and blue gloves "
        "cover his hands."},
  {"Human_Astrea359",  // 359
        "A small boy of about ten in a ready stance, a long steel spear held low at his side, its head a broad "
        "blade crossed by a short bar. His tousled light-brown bob flicks out over his ears above large brown eyes "
        "and a set mouth. A long black coat hangs open to his knees, big flap pockets at the hips and a red upper "
        "sleeve marked with lettering, a black and white emblem and black stripes. Under it an orange hoodie is "
        "zipped over a white shirt and thin black string tie, crossed by a white strap and belt. Black shorts, "
        "black fingerless gloves, white knee socks and trainers."},
  {"Human_Astrea361",  // 361
        "A white Shiba Inu standing four-square, a short knife clamped crosswise in his jaws. He has pricked "
        "pointed ears, two grey brow spots above red eyes, grey shading over his back and a thick curled tail. A "
        "heavy grey metal collar with a glowing blue glass dome rings his neck over a cream vest and a black padded "
        "harness with brass buckles, a small white wing at its back and a small brass tag hanging at his chest. A red armband "
        "with black lettering and stripes circles one foreleg."},
  {"Human_Astrea570",  // 570-579, 590-599
        "A slim young man standing turned a little aside, one red-gloved hand loose at his side and a short knife "
        "held low in the other. Messy dark hair falls over a white mask that covers his eyes, its edges flaring to "
        "points at the temples, the eyeholes ringed in black. A black coat with a tall upturned collar falls to his "
        "ankles, its tails split at the back and its sleeves ending in wide turned-back cuffs, over a dark buttoned "
        "waistcoat with a white pocket square. Dark trousers and pointed boots."},
  {"Human_Astrea357",  // 357
        "A slender android girl in a wide fighting stance, a long gold axe raised over one shoulder, its "
        "head a squat gold cross. Her short blue-black bob is held by a gold band whose butterfly visor, red panes "
        "set in gold lattice, is folded down over her face to the chin, a round disc pierced by a long gold spike "
        "at each ear. Her body is seamless dark grey, with white joints showing at the wrists and knees. A spiked "
        "gold belt holds hip plates of red glass in gold frames over a skirt of long slate-grey blades shaped like "
        "feathers."},
  {"Human_Astrea362",  // 362
        "A tall teenage girl standing straight, a slender rapier held low in one hand, its bowl-shaped guard "
        "polished bright. Long, heavy crimson hair falls in waves past her shoulders, a long fringe hiding one red "
        "eye. A white blouse with fine pleats and full puffed sleeves sits under a hard black vest with brass studs "
        "and a tall collar, a big red bow tied at her throat. A long black skirt flares to her shins below a white "
        "belt with a holster at the hip. Long black gloves reach her elbows, a grey cape hangs from one shoulder, a "
        "red armband circles one sleeve, and tall black boots finish it."},
  {"Human_Takaya",  // Takaya
        "A gaunt, bare-chested man. Long, wavy silver-grey hair falls past his shoulders, held off his face by a "
        "thin dark circlet, over sunken cheeks, stubble and yellow eyes. Purple and red tattoos of serpents and "
        "suns wind down both arms from shoulder to wrist. Below his pale, ribby torso he wears faded light-blue "
        "flared jeans, torn across the thighs, on a white studded belt, a revolver tucked into the front of it and "
        "a ragged scrap of blood-red cloth hanging behind one hip, with worn dark sandals."},
  {"Human_Astrea363",  // 363
        "A slim teenage girl with a long white bow held low in one hand and a quiver of arrows over her shoulder. "
        "Her chin-length light brown hair flicks out at the ends, a side-swept fringe above big brown eyes and a "
        "pale grey choker at her throat. A long black coat hangs open over her, big flap pockets and a red armband "
        "on one sleeve, above a pleated pink top, a white shirt with a wide pointed collar and a big red bow. A "
        "white leather strap crosses her chest, a short black skirt ends above a buckled white strap round one "
        "thigh, and black fingerless gloves cover her hands."},
  {"Ps0001_000",  // Archangel
        "A dark-skinned man in the full kit of a medieval knight, a great pair of crimson feathered wings sweeping "
        "up around him. His round silver helmet has a perforated faceguard, gold trim and a tall spike flying a "
        "little red pennant marked with a black glyph, and beneath it his eyes glow green. He wears fine silver "
        "chainmail over gold-edged plate, a red leather strap across his chest, and a white tabard striped down the "
        "middle in red with a black star and glyph, cinched by a studded red belt. He carries a plain long sword."},
  {"Ps0001_010",  // Asura
        "A towering man with bright red skin, a powerful bare chest and six arms fanning from his shoulders, each "
        "ringed with gold bands. His head bears faces on three sides, the front one scowling with pale blue eyes "
        "under a tall spiked gold helmet. Broad gold shoulder plates join a gold collar, a thin gold chain loops "
        "across his chest and a white sash falls from one shoulder. A gold buckle shaped like a snarling beast's "
        "face holds a skirt of layered gold plates over patterned white cloth, split in front to show his legs, and "
        "gold rings are stacked at his ankles above bare feet."},
  {"Ps0001_020",  // Atavaka
        "A figure with green skin, a lean, muscled bare torso and eight arms spreading around him like a wheel. His "
        "head is a cluster of scowling faces with blood-red eyes and a red mark on the brow, under spiky royal-blue "
        "hair and a gold diadem, a smaller head with a blue topknot rising on top. Silver hoops hang from his ears. "
        "White scarves stream over a blue sash, baggy white trousers and ornate gold knee guards. His hands carry a "
        "tall gold trident hung with a red tassel, a gold sword, a ritual sceptre and a long coiled rope."},
  {"Ps0001_030",  // Attis
        "A slender youth wrapped from neck to toe in worn tan bandages like a mummy, outlining a lean, muscled "
        "body, smooth at the groin. The body stops at the tops of his thighs, and his bandaged legs hang below it "
        "with a gap where the thighs should be. Shaggy blond hair spills from his head, and two short, dark curved "
        "horns rise through the bandage binding his brow. His teal-skinned face is crossed by pale bands, leaving "
        "narrow golden eyes showing, and his teal forearms and feet carry the same stripes. Ragged bandage ribbons "
        "stream from his shoulders and heel, and one hand holds a small curved blade."},
  {"Ps0001_040",  // Atropos
        "A tall, slim woman in a skin-tight black bodysuit finely pinstriped in grey, covering her from the neck to "
        "the ankles and moulding her breasts and buttocks, smooth, no nipples shown, with black gloves and bare "
        "feet. Her head is swallowed by a tall grey cylinder of woven, interlocking lattice, like a basket or a "
        "cage, rising well above her crown and split down the front by a narrow gap. Through it shows a pale face "
        "with golden eyes and teal hair under a braided gold band. One hand holds a slender golden needle, and a "
        "long, thin black thread trails from her."},
  {"Ps0001_050",  // Ananta
        "An enormous serpent whose seven cobra heads rise together from one trunk and fan out like the fingers of "
        "an opening hand. Each broad, flared hood is salmon-pink and ribbed in front, sea-blue scales behind marked "
        "with pale green rings, and each head stares down with small yellow eyes. Ornate gold bands clasp the necks "
        "together, and below them a gold collar with a hanging gold ornament holds a draped white cloth. Beneath, "
        "the body bends to the ground and becomes one long blue and pink tail stretching far away behind it."},
  {"Ps0001_060",  // Anubis
        "A jackal-headed figure, jet black from head to foot, sitting cross-legged in mid-air with his back "
        "straight. He has a long, narrow muzzle and two very tall, pointed ears, and his red-rimmed eyes have teal "
        "irises. A blue and white striped headcloth drapes behind his head in two flat lappets. A broad silver and "
        "gold collar with a red inner band circles his neck, silver bands ring his arms, and he wears a white "
        "pleated kilt tied with a teal sash. One hand holds up golden balance scales with two hanging pans."},
  {"Ps0001_070",  // Abaddon
        "A colossal mound of olive-green flesh, wider than it is tall, made almost entirely of a gaping mouth. Its "
        "lumpy hide is covered in small pointed warts, and the whole bulk slumps down behind like a melting hill. "
        "Near the top, two round yellow eyes and a flat nose sit above a vast open maw ringed with big, square "
        "white teeth, its throat a deep red cavern with a dangling uvula and a huge red tongue rolling at the "
        "bottom. Small clawed hands poke out at either side of its base."},
  {"Ps0001_080",  // Apsaras
        "A slender dancer with smooth pale blue skin, poised on bare toes. Her navy hair is pinned into two round "
        "buns under a silver circlet with a blue teardrop jewel, her golden eyes heavy-lidded, blue gems at her "
        "ears and throat. A skin-tight, sleeveless white leotard, wrapped across the chest and edged in silver, "
        "moulds her breasts and belly, no nipples shown, and covers her back. Below a belt of glossy blue "
        "teardrops, a short skirt of sheer mint-green silk hangs at her sides and back, open in front, where the "
        "leotard is cut high over her hips, her legs bare. A sheer green ribbon arcs over her head."},
  {"Ps0001_090",  // Arahabaki
        "A squat, chunky figure shaped like an ancient Japanese clay idol, cast all over in dark teal stone with a "
        "faint mottled sheen. Its big round head is dominated by two enormous goggle eyes, each shut to a thin "
        "glowing orange slit inside a spiky rim, above a small round open mouth, with a tall ornamental finial like "
        "a crown on top. The body is all bulging curves: wide rounded shoulders flaring into short ridged stumps of "
        "arms with small claws, two round swellings on the chest, a flared skirt-like waist and thick, bulbous "
        "legs."},
  {"Ps0001_100",  // Ara Mitama
        "A glossy, blood-red spirit shaped like a giant comma: a big round head that tapers down and curls into a "
        "long pointed tail, like the curved jewel of Japanese tradition. There is no body, only that smooth, plump "
        "teardrop of red, larger than a person's torso. Its face: heavy, deeply furrowed brows, white eyes outlined "
        "in black, a flared nose and a wide, grimacing mouth baring a solid row of clenched white teeth."},
  {"Ps0001_110",  // Alice
        "A little girl with long, straight blonde hair, a fringe cut straight across her brow and a white headband, "
        "large amber eyes in a pale, doll-like face and small, unsmiling lips. She wears a royal purple dress with "
        "short puffed sleeves cuffed in white, a frilled white collar and a thin black ribbon at the throat. A "
        "broad white sash ties in a big bow at her back, a frilled white petticoat peeks below the full skirt, and "
        "she stands in black strapped shoes."},
  {"Ps0001_120",  // Alilat
        "A tall, double-pointed crystal of dusky rose stone standing on end, a four-sided column as tall as a "
        "person that narrows to a sharp point above and below. Deep red lines are cut into every face, each showing "
        "the same squat, nude female idol: a domed head banded with stripes, two almond eyes, full round breasts "
        "with a small ring for each nipple, a narrow waist and wide hips over short, stubby legs. On each pointed "
        "end sits a ring within a ring on a straight bar, like an eye."},
  {"Ps0002_000",  // Inugami
        "A black dog's head on a very long, thin white body that hangs straight down like a strip of cloth, ending "
        "far below in a long, pale, feathery tail. The head is jet black with tall pointed ears, small red eyes, a "
        "tangled red sigil on its brow and a grinning mouth crammed with sharp white teeth and red gums. Just under "
        "the neck two thin white forelegs dangle, tipped with black claws, and far down the body two small hind "
        "legs hang limp."},
  {"Ps0002_010",  // Incubus
        "A wiry little demon with dusty pink skin over a scrawny, rib-showing body, a shaggy black ruff on his "
        "chest, his spindly arms and shins darkening to black at the claws. His bald, egg-shaped head sprouts "
        "pointed ears and two long curling antennae above narrowed yellow eyes, a jutting chin and a wide, toothy "
        "grin. Tall bat wings rise over him, pink bony struts with black membrane. He wears only skimpy black "
        "briefs, and from their front a long, curved red horn spotted with black juts forward and up from his "
        "crotch. A whip-thin tail ends in an arrowhead; a chained cuff rings one ankle."},
  {"Ps0003_000",  // Virtue
        "An angel that seems carved whole from dark green stone flecked like weathered bronze. She hangs in the "
        "air, nude, in a strong twist: hips turned so her bare buttocks face the same way as her chest, one knee "
        "drawn forward, bare feet pointed down. Her arms are folded tight across her breasts, hiding them, and her "
        "head is turned aside and lowered. Her body is smooth as polished sculpture, the crotch smooth with nothing "
        "modelled, her short hair softly waved. Long, narrow feathered wings sweep down from her shoulders almost "
        "to her feet, the same green stone."},
  {"Ps0003_010",  // Vasuki
        "A small, many-armed figure perched on top of an immensely long, thin snake's tail of purple scales that "
        "stretches far below him to a needle point, so he seems a head and shoulders. Around his chest a wheel of "
        "bare arms fans out on every side, each banded in grey and gold bracers. His pale face is painted purple "
        "around the eyes, long red hair falling behind. Above it rise a gold crown, a grey cobra's hood painted "
        "with two staring green eyes, a gold spire and two long gold feelers."},
  {"Ps0003_020",  // Valkyrie
        "A young woman with a blood-red horse beneath her, a cape falling from her shoulders, brown inside and "
        "cream outside. Her fitted brown leather bodysuit leaves her shoulders bare and is plated with silver scale "
        "armour down the sides of the chest and over the hips; brown sleeves with silver cuffs cover her arms, and "
        "she holds a silver sword in each hand. Her golden hair sweeps up into a tall, curling crest, and a silver "
        "half-mask with little wings at its sides frames teal eyes above red lips. The horse has a flame-like red "
        "mane and tail tipped in gold, a round red shield slung at its side."},
  {"Ps0003_030",  // Vishnu
        "A four-armed man with smooth golden-yellow skin and a lean build, standing tall and barefoot. His long "
        "black hair is drawn up into a topknot under a tall silver crown, framing a face with teal eyes and a "
        "slight smile. A braided silver cord loops around his body and curls up behind his shoulders into two great "
        "scrolls. A pale blue wrap skirt covers his hips. His four hands hold a heavy silver mace, a pink spiral "
        "conch, a silver ring-shaped discus and a pink lotus."},
  {"Ps0003_040",  // Uriel
        "An archangel with smooth pale blue skin, a straight, upright bearing and two great wings arching from his "
        "back, their tips sweeping down past his knees. His young face, under short, neat brown hair, has golden "
        "eyes. He wears fitted magenta armour under a long white tabard edged in gold and marked with gold crosses "
        "down its length, bound by a gold sash whose ends hang to his shins. In one hand he holds a long sword with "
        "a gold hilt, its blade shading from blue to violet."},
  {"Ps0004_000",  // Eligor
        "A demon knight mounted on a dark navy horse, sealed head to foot in blood-red plate armour, every limb "
        "sheathed in stacked, ridged plates. His closed helm is crowned with two curving brown ram's horns, two "
        "small white eyes glinting through its visor slit, and a shaggy grey fur mantle bunches over his shoulders. "
        "A long dark purple cape hangs behind him, and he levels a long, thin spear. His horse is near black, with "
        "a wild, pale silvery-green mane and tail."},
  {"Ps0004_010",  // Angel
        "A winged woman, slim, long-legged and barefoot. A dark navy blindfold printed with a single open eye "
        "covers her eyes above just-parted red lips. From a navy collar a strap runs straight down her front to "
        "tiny navy shorts, a heavy silver chain riveted along it and hanging on past her knees. Otherwise she wears "
        "only a narrow band across her breasts, covering the nipples and leaving their undersides bare, and a wide "
        "belt at her waist, her belly bare around it. Behind, two straps run from the blindfold's knot down her "
        "bare back to the shorts. Wavy dark blonde hair falls loose, and broad white-grey wings spread wide."},
  {"Ps0005_000",  // Okuninushi
        "A slim young man of ancient Japan with a fine-boned face, brown eyes and long straight black hair that "
        "hangs past his shoulders in front, the rest looped into two round coils on top of his head and held by a "
        "thin red headband. He wears armour of small grey metal plates laced in rows with red cords over a white "
        "robe and baggy white trousers. A necklace of curved orange jewels sits at his throat, and he holds a long, "
        "straight, double-edged sword."},
  {"Ps0005_010",  // ?
        "A tall, lean man with dusky purple skin and a hard, muscled body, standing barefoot and nearly bare. His "
        "long black hair falls past his shoulders from under a gold helmet, two tall, slender gold horns rising "
        "straight up from it like blades. Beneath it his eyes glow pale white. A white cloth is wrapped low on his "
        "hips, and a long white cloak falls from his shoulders to the ground behind him. He grips a long, slender "
        "dark spear."},
  {"Ps0005_020",  // Ose
        "A tall leopard-man with tawny spotted fur over a lean, sharply muscled body, his chest and belly bare and "
        "a long spotted tail behind. His cat's face rises out of a tall green collar, teal eyes narrowed and a "
        "wide, toothy grin under his whiskers. A short green cape over his shoulders becomes a long cloak to the "
        "ground, green outside and dark wine-red within. A narrow silver plate covers only his groin, and a gold "
        "sheath hangs at his side. He holds a needle-thin rapier."},
  {"Ps0005_030",  // Oni
        "A huge, burly ogre with brick-red skin, slab-like shoulders and thick, bulging arms and legs. Two short "
        "black horns jut from his head beside a single tall spike of blond hair, and his face is like a scowling "
        "demon mask: glowing blue eyes under a heavy brow, a hooked nose and a broad mouth crammed with jagged grey "
        "fangs. A short navy cape with a white collar covers his shoulders; baggy navy shorts sit under a dark "
        "sash. He swings a huge iron cleaver on a long pole."},
  {"Ps0005_040",  // Oberon
        "A slender winged man dressed like a toy soldier, framed by four huge butterfly wings, dark grey-green "
        "veined in black, the lower pair dotted with yellow spots and trailing long swallowtails nearly to his "
        "ankles. His face is pale as porcelain, with ice-blue eyes and a faint smile, straight black hair falling "
        "to his shoulders under a tall gold crown set with red jewels. He wears a red military jacket with puffed "
        "red shoulders and white sleeves, short flared red trunks, white tights and tall black boots, and holds a "
        "slim rapier."},
  {"Ps0005_050",  // Omoikane
        "A human brain the size of a boulder, hanging in the air, pinkish-orange and deeply folded, with two round, "
        "glossy blue eyes set low on its front where a face would be. From its underside dangles a tangle of long, "
        "limp, fleshy tendrils like a jellyfish's, and one straight stalk drops far below to a pointed, leaf-shaped "
        "tip. Thin fleshy rods spear clean through it from side to side, sticking far out on both sides like pins "
        "through a specimen, some ending in more staring blue eyes, others in flat, frilled tips like fins."},
  {"Ps0005_060",  // Orthrus
        "A huge two-headed hound, bigger than a horse, its two wolfish heads side by side at the front of one lean, "
        "long-legged body of dull mustard-gold fur. Each head has tall pointed ears, purple inside, piercing teal "
        "eyes and a snarling mouth full of sharp teeth, and both are buried in a shaggy dark teal-black mane "
        "bristling in spikes over the shoulders. Behind it a startlingly long, thin tail of purple segments, a row "
        "of small spikes along its top, juts straight out, several times the length of the body."},
  {"Ps0005_070",  // Orobas
        "A tall, wiry horse-man standing upright on a horse's hind legs, the knees bending backward to tan hooves. "
        "His man-shaped body is deep crimson, lean and ribbed, fading to pale cream on the chest, throat and lower "
        "legs. He wears nothing, and his groin is smooth, with nothing modelled. On his shoulders sits a full "
        "horse's head with glinting green eyes and flat teeth bared in a stiff, toothy grin. A thick, wild mane of "
        "dark green hair tumbles over his head and shoulders, and a long green tail sweeps out behind him."},
  {"Ps0005_080",  // Onmoraki
        "A scrawny little creature like a plucked chicken wearing an onion for a head. The head is a big, pale "
        "cream bulb topped by a twisting green shoot, with two sleepy, half-closed eyes and a wide black grin "
        "slashed right across it; it does not sit on the shoulders but hangs out in front, held by a thin, striped "
        "neck that curls from the back of the bulb. Below is a round, pot-bellied body, spindly arms and skinny, "
        "bony bird legs."},
  {"Ps0011_000",  // Kali
        "A six-armed woman with blood-red skin, her arms fanned out around her like a wheel, four of them "
        "gripping long, sweeping curved blades. Her black hair is slicked back to her shoulders, a green jewel sits "
        "like a third eye in her forehead, and her green eyes sit above a mouth showing small fangs. Her torso is "
        "cased in a ribbed silver breastplate, a green eye set at her belly. A grey apron marked with a great "
        "spiral hangs over a navy fringed skirt, and a girdle of grinning skulls rings her hips."},
  {"Ps0011_010",  // Ganesha
        "A big, pot-bellied elephant-headed figure with dusky blue skin, standing square on sturdy legs and broad bare "
        "feet. Huge pink-lined ears fan out beneath a gold domed helmet topped by a stacked gold crown, and his "
        "yellow eyes sit above the trunk. One white tusk curves out; the other is snapped off short. A wide collar "
        "of green bands and gold plates covers his shoulders, a string of gold beads hangs over his round belly, "
        "and a white loincloth wraps his hips. He holds a long curved sword."},
  {"Ps0011_020",  // Hua Po
        "A small, slender fairy with red skin and four large, gauzy butterfly wings that shade from yellow-green "
        "through purple to deep blue at the tips. Her hair is black at the crown and falls in two straight, blunt "
        "curtains of bright orange-gold either side of her face, framing big green eyes and a small smile. She "
        "wears a short cream tunic dress in the Chinese style, with a high collar, its long sleeves printed with "
        "blossoms, and little orange slippers on her bare red legs."},
  {"Ps0011_030",  // ?
        "A tall, winged woman with sage-green skin, long wavy black hair swept back from her face, amber eyes and "
        "a faint smile. Two great feathered wings rise from her back, pale grey-green in front and rich green "
        "behind. Her chest and belly are cased in a gold cuirass moulded to her breasts and stomach, above a long, "
        "flowing white gown banded in crimson and patterned with red diamonds at the hem. In one hand she holds a "
        "slim sword, in the other a long stem of orange lilies."},
  {"Ps0011_040",  // Garuda
        "A great bird-man with a lean, tan human body hunched forward, his eagle's head thrust out ahead of him and "
        "two broad brown feathered wings spread wide where his arms would be. His head has a hooked yellow beak and "
        "blue eyes under a tall, ornate gold headdress. A red cloth wraps his hips, long banners of red, white and "
        "blue swirls hang down his front, gold bands circle his ankles above bare feet, and a long, stiff, pointed "
        "tail juts out behind him like a spear."},
  {"Ps0011_050",  // Ganga
        "A slender woman of pale blue-white skin from the hips up, rising from an immensely long serpent's tail "
        "that runs straight down to a needle point, silvery scales behind and banded dark grey in front. Her arms "
        "spread into long pale spines webbed with coral-red membrane, like a fish's fins. A tall stacked gold crown "
        "sits on her head, a pleated cream veil rising behind it, a red jewel on her brow; her eyes are pale green. "
        "Two gold cups set with green gems cover her breasts, pink tassels hanging beside them on cords from her "
        "ears; her belly is bare past the navel to where the scales begin."},
  {"Ps0012_000",  // Kaiwan
        "A huge five-pointed star with a face at its heart, hanging upright. Its spikes are charcoal black slashed "
        "with wavy grey stripes, front and back, the back plain black at its centre. In the centre of the front "
        "sits a long, pale grey face with pointed ears, a ridged, lilac-tinged forehead, deep lines down the "
        "cheeks, a heavy downturned mouth and small blood-red eyes under a heavy, lowered brow. Around it writhe "
        "thick, twisting purple tendrils, curling up like smoke above the head and trailing down in a long, ragged "
        "beard."},
  {"Ps0012_010",  // Kikuri-Hime
        "A tall, slender woman with dark charcoal skin, pale blue eyes and pale blue lips, barefoot and very "
        "straight. Very long, straight white hair falls from her crown to below her waist, and at each side of her "
        "head sits a big pink-red ornament shaped like a lotus seed pod. Her fitted top is banded in red, cream and "
        "black; at her hips two great round lotus buds, pink with green petals, sit like a belt, with long white "
        "tassels hanging below. A vast pleated red mantle falls from her arms to the ground."},
  {"Ps0012_020",  // Chimera
        "A three-headed beast larger than a horse, a lion, a goat and a serpent sharing one sleek tawny body. At "
        "the front a snarling lion's head is buried in a thick, shaggy golden mane, red-eyed and baring its fangs. "
        "Rising from its back is a long-necked black goat's head with a flowing grey-black mane, yellow-green eyes "
        "and long ridged horns curving up and back. Its tail is an enormous serpent in bright blue scales banded "
        "with purple, stretching far behind to a blue snake's head."},
  {"Ps0012_030",  // Cybele
        "A tall, curvy woman with vivid blue skin, nude, with nothing on her but white paint: swooping stripes "
        "curve over the top of each full breast, cross her belly, mark a white triangle over her crotch and spiral "
        "down her arms, hips and long legs. Her body is smooth, with no nipples or genitals modelled. Long ridged "
        "brown ram's horns curl from her head, and glossy black hair falls over one eye in front and in a long "
        "ponytail to her thighs behind. She has pointed ears, amber eyes and dark lips curled in a smile. In each "
        "hand she holds a slim curved sword with a bronze hilt."},
  {"Ps0012_040",  // Girimekhala
        "A massive, pot-bellied elephant demon with teal-blue skin streaked with dark, tiger-like stripes, its huge "
        "head stooped low on its shoulders. A single great purple eye stares from the middle of its brow above a "
        "long trunk, broad ears and two big curving ivory tusks. Heavy gold shoulder guards with curling engravings "
        "cap its shoulders over a dark collar, a thick black sash wraps its swollen belly with a round gold "
        "medallion hanging below, and gold bands ring its arms and ankles. It holds a long curved sword."},
  {"Ps0012_050",  // King Frost
        "A small crowned snowman perched on top of an enormous golden war machine. His head is a round white snowball "
        "with two oval black eyes and a wide black grin with two little fangs, framed by a powdered, curly blond "
        "wig. A tall, spiked gold crown with a white snowflake on its front rises above. Below him swells a huge "
        "dome of riveted gold metal, a big padlock on its front and arched wheel openings at the sides. A white "
        "mitten holds out an outsized gold key."},
  {"Ps0013_000",  // Queen Medb
        "A long-legged woman with no skin in view. Lilac-pink hair rises in a wild cloud around her head, and a "
        "thick lock hangs from under her chin down the middle of her chest to below her breasts. A sharp green mask "
        "with red eye slits hides her face. A cropped bolero of cream scales covers her shoulders and arms and "
        "closes in a band under her breasts, its open front showing a silver bra; below, a skin-tight bodysuit in "
        "green, purple and cream chevrons clings to her hips and legs. Lilac fur cuffs swallow her forearms above "
        "clawed red gloves, and a cape of cream scales falls behind her."},
  {"Ps0013_010",  // Cu Chulainn
        "A tall, slim armoured man standing straight, long straight black hair falling past his shoulders under a "
        "white circlet set with a violet diamond above his brow. His eyes are pale blue, his mouth unsmiling. He wears "
        "sleek white armour traced with violet lines, with a high collar, layered shoulder plates, over a short "
        "skirt of dark mail, with dark violet gloves and tall violet boots. A long pale grey cape falls behind him "
        "to the ground. He holds a very long, slender spear."},
  {"Ps0013_020",  // Kumbhanda
        "A gaunt, skeletal ghoul standing hunched with its bony knees bent and splayed, its dark green-black flesh "
        "stretched over ribs, spine and long, knobbly limbs that end in clawed hands and feet. Its head is a long "
        "grey face like a horse's skull, fixed in a grin of flat teeth, with glowing yellow eyes and lank dark red "
        "hair hanging to its chest. A long blood-red cloak tied at the throat hangs open in front and falls behind "
        "it to the ground. On top sits a wide, flat red hat, its brim hung all round with long cords ending in "
        "barbed hooks. It holds a curved, rusty blade."},
  {"Ps0013_030",  // Kushi Mitama
        "A big, glossy, olive-green bead shaped like a comma, its round head sweeping off to one side into a long, "
        "pointed, curling tail, like an ancient curved jewel. Across the round part is a face: one eye screwed shut "
        "in a squinting wink under a furrowed brow, the other wide and white under a high, arched black brow, and a "
        "crooked smirk showing a sliver of white teeth. It has no limbs and nothing else on it."},
  {"Ps0013_040",  // Kurama Tengu
        "A powerful mountain goblin dressed as a wandering ascetic, with vivid blue skin and a broad, muscular "
        "build. His long blue hair is swept back into a sharp crest, a small black box-cap on his forehead, green "
        "lightning-like marks run down his face, and his red eyes are hooded. He wears white robes with a gold "
        "stole hung with big round tassels, black-and-white striped baggy trousers and straw sandals. Large wings, "
        "grey-white in front and deep blue behind, rise behind him, and he holds a conch."},
  {"Ps0013_050",  // Gurulu
        "A tall, gaunt bird demon with a dark, inky purple-black body caged in a pale grey skeleton worn on the "
        "outside: ribs, spine, hips and leg bones clamped over it like armour. Its head juts forward on a stooped "
        "neck, a bird's skull with a long hooked beak, a sharp horn sweeping back from the crown and a red jewel on "
        "the brow. Two huge wings of ragged black-violet feathers span far to either side, and its feet are bony "
        "talons. It carries a long staff."},
  {"Ps0013_060",  // Clotho
        "A slender, poised woman with porcelain-pale skin and amber eyes. Her golden-blond hair is shaped into a "
        "full, rounded bob, two bright green spools of thread wound into it at either side of her face. A "
        "high-necked, close-fitting white suit covers her from throat to ankle, her hands in black gloves and her "
        "feet bare. From her waist hangs a tall cylinder of a skirt woven in a dark grey lattice like a loom's "
        "work, open down the front. In one hand she holds a black and gold handle trailing a single long, fine "
        "thread."},
  {"Ps0014_000",  // Quetzalcoatl
        "An immense winged serpent caught in level flight, its impossibly long, thin body of pale sea-green scales "
        "stretched out straight behind it to a fine, tapering tail. Just behind its head bursts a great upright fan "
        "of frosty, pale blue feathers like a ruff, and two vast, slender wings of white and lavender-grey feathers "
        "spread wide on either side, far broader than the body is thick. Its head is a snake's, with glowing red "
        "eyes and jaws wide open on a pink mouth and sharp fangs."},
  {"Ps0014_010",  // Genbu
        "A giant tortoise walking low on thick, tan, scaly legs with sharp claws, its broad domed shell made of "
        "deep teal-black plates outlined in bright magenta lines. Its long-necked tan head has green eyes, a curved "
        "beak open on small fangs, and a dark, bristly beard hanging beneath its chin. From its rear an enormously "
        "long serpent stretches straight out behind it, scaled in red-orange with a row of dark spikes along its "
        "back, ending far away in a maned red-orange snake's head that faces backwards."},
  {"Ps0015_000",  // Koumokuten
        "A broad, thickset temple guardian with dark blue skin, standing square in armour with a writing brush in "
        "one hand and a green scroll in the other. His face is set in a deep scowl, heavy brows knotted over narrow "
        "white eyes, his black hair drawn into a high topknot clasped by a red and gold flame ornament. Maroon "
        "plates cover his chest over orange robes, snarling beasts' heads guard his shoulders, and a white sash is "
        "knotted above a long armoured skirt."},
  {"Ps0015_010",  // Kohryu
        "An immense golden dragon, its serpent body stretched long and low behind it to a needle-fine tail, small "
        "spines running down its back. Its head bristles with a ruff of golden whiskers around wide red eyes and a "
        "snarling mouth of small teeth, and above it rises a towering crown of branching golden antlers fanned out "
        "around a tall V-shaped crest. Each of its four clawed feet grips a large glossy orb, one red, one blue, "
        "one smoky black and one pale lavender."},
  {"Ps0021_000",  // Saki Mitama
        "A floating drop of polished gold shaped like a comma or a curved jewel bead: a round, egg-smooth head "
        "whose top sweeps off sideways into a long, tapering tail that curls back on itself like a wisp in the "
        "wind. On the round end is moulded a face, thin arched brows, eyes closed in crescents, a small straight "
        "nose and a soft smile, the lips just parted. It has no body, limbs or clothes, only that single bright "
        "shape."},
  {"Ps0021_010",  // Succubus
        "A long-legged demon woman in a high-necked black leotard. In front it runs from throat to crotch, smooth "
        "over her breasts with no nipples shown, cut away at each side from armpit to hip, baring the outer curve "
        "of each breast, and high over the hip bones. Her back is bare to the waist, where it narrows to a thong "
        "between bare buttocks. Black opera gloves and thigh-high stockings cover her arms and legs. Bat wings, "
        "crimson inside and navy outside, tower over her; a black tail ends in a spade. Dark blonde hair, pointed "
        "ears, blue eyes, a red heart on her choker, a chained cuff on one ankle."},
  {"Ps0021_020",  // Satan
        "A colossal winged serpent rearing up from a thick, dark navy tail that bends to the ground and runs far "
        "behind it. Its lean, ribbed blue torso holds a small horned demon's face with yellow eyes, a gold point in "
        "its brow and a fanged, gaping mouth, under a tall segmented crest arched like a scorpion's tail. Tier upon "
        "tier of great wings fan out around it, deep blue outside and blood red within, each ending in a clawed "
        "hand, steel blades jutting between them. Two immensely long, jointed bone-grey spines slant down from its "
        "sides."},
  {"Ps0021_030",  // Sati
        "A slender woman in black from head to foot, her face hidden below pink-red eyes. A black hood covers her "
        "black bob, a crown of scalloped gold medallions on her brow, and a black veil with looping gold chains "
        "hangs over her nose and mouth. Her gown wraps across her chest under ribbed gold trim, belted in scalloped "
        "gold. Below the belt the skirt opens down the whole front over a black high-cut brief, baring the front of "
        "each thigh from the crotch to just above the knee; loose black trousers cover the rest to gold cuffs at "
        "her bare feet, and banded tiers fall behind to the floor."},
  {"Ps0021_040",  // ?
        "A tall, lean, muscular figure like an anatomy chart come to life, bright red muscle panels laid over pale "
        "bone-grey bands, each edged in a crisp white line, its groin a smooth red panel with nothing modelled. Its "
        "bald red head is tipped back so the face looks up at the sky, a pale grey mask with sharp blue eyes and an "
        "open red mouth, a tall curved crest sweeping from the crown. Its hands are smooth red mitts, its legs "
        "taper to pointed red tips, and in the hollow of its belly sits a perfectly round black orb."},
  {"Ps0021_050",  // Samael
        "A huge, flat crimson serpent stretched out straight and level as a thrown spear, its long, blade-thin body "
        "of rough red hide slashed with diagonal black stripes and dark purple underneath, tapering to a needle "
        "point far behind. Its head is broad and blunt, craggy red with a short horn and a cluster of glossy blue "
        "eyes, one large in the middle and smaller ones around it, above a heavy purple jaw. From its shoulders run "
        "long, thin red struts like the bare bones of wings, hooked claws hanging from them."},
  {"Ps0021_060",  // Sarasvati
        "A woman with warm brown skin, long black hair, blue eyes and gold-painted lips, a long-necked wooden "
        "sitar floating upright at her side. A tall golden crown set with blue gems rises to a small golden urn, "
        "ringed behind by a gold halo. She wears a high-necked emerald top edged in gold and black stripes under a "
        "white short-sleeved jacket and overskirt, a sapphire-studded gold belt, and full green trousers gathered "
        "at her bare ankles, pale silk scarves drifting by her shoulders."},
  {"Ps0021_070",  // Thunderbird
        "A great stylised bird carved as if from dark slate, smooth and upright like a totem pole rather than "
        "feathered. Its narrow, bulb-shaped head is capped by a rounded crest, with two round, fiery orange eyes "
        "and jagged lightning-bolt grooves cut down its face. Two massive wings arch up from its shoulders and "
        "sweep down to long curved points, ribbed underneath in grooved black bands. Two small taloned hands cradle "
        "a long red oval at its chest, and below, its body flares into a wide, forked tail."},
  {"Ps0021_080",  // Sandalphon
        "A tall angel built like a gleaming golden statue, his polished gold body jointed like armour, his face a "
        "gold mask with bright blue eyes under a silver helmet cut in a sharp, straight-fringed bob. A long, "
        "sleeveless green tabard bearing a big red cross hangs to his ankles, bound by a red sash whose long tails "
        "slant away to the ground. Silver plates with round sun-wheel medallions sit at his shoulders, elbows and "
        "knees. A golden horseshoe arch rises over his back, and behind it spread vast wings of long, pale silver "
        "blades."},
  {"Ps0021_090",  // Sandman
        "A lanky little imp whose whole head is a polished black and silver crescent moon, its thick curve forming "
        "skull and jutting chin. Pointed grey elf ears stick out at the sides, narrow amber eyes look out "
        "half-lidded, and below a black triangle of a nose curls a thin grin. His skinny body is sheathed in a snug "
        "dark red bodysuit with silver rings at wrists and ankles, ending in curly-toed red slippers. In one hand "
        "he hauls a fat burlap sack, stitched shut and banded in black."},
  {"Ps0022_000",  // Siegfried
        "A tall, lean young man with orange-red skin and a hard, muscled build, standing easy with a long "
        "blue-steel broadsword in his hand and a second blade hanging at his hip. Long, shaggy greenish-blond hair "
        "spills from under a crimson spiked helmet over a face with blue eyes. His sleeveless tunic is covered in "
        "crimson diamond plates studded with silver, over a high collar of black mail, a black strap hung with "
        "silver rings slanting across his chest. A round shield with an embossed silver face rides on his back."},
  {"Ps0022_010",  // Shiisaa
        "A stocky lion-dog the size of a pony, all bright yellow body and stout legs planted wide on big "
        "white-clawed paws. Its huge round head grins from ear to ear over rows of square white teeth, with round "
        "staring eyes ringed in red under bushy curled brows. A thick teal mane and beard carved into tight curls, "
        "darkening to red at the tips, frames the face and rises to a tall spike on its crown, and more teal curls "
        "sprout at its legs and in its big swirling tail."},
  {"Ps0022_020",  // Shiva
        "A lean, muscular man with deep blue skin and four arms, standing tall beside a golden trident taller than "
        "he is. His long black hair is piled into a topknot with a gold finial and a silver crescent moon, and on "
        "his brow three pale stripes cross a vertical third eye above a faint smile. Dark prayer beads hang on his "
        "bare chest, a teal serpent winds around his shoulders and waist, and a fur-edged leopard-skin wrap hangs "
        "over a long crimson sash; he holds a conch and a small drum."},
  {"Ps0022_030",  // Shiki-Ouji
        "A tall, spindly figure cut from flat, sharp-cornered planes, as if folded from stiff paper. Its front is "
        "split straight down the middle, one half white and the other black, and its back is blood red and black "
        "with a column of black script painted down it. A great crescent, half black and half white, sweeps up like "
        "horns over a small skull face with a fringe of paper strips for a jaw. Angular plates jut from its "
        "shoulders, a short skirt of layered paper strips flares at its hips, and its long fingers end in claws."},
  {"Ps0022_040",  // Jikokuten
        "A broad, square-shouldered general in heavy armour, standing solid with a long straight sword at his feet. "
        "His face is a golden mask locked in a scowl, heavy black brows drawn down over white eyes and a thick "
        "curled black moustache, under a dark green helmet banded in gold with a gold flower boss, a red plume and "
        "silver wings over the ears. His armour is dark green lamellar trimmed in gold, snarling lion heads on the "
        "shoulders, a red cloth falling from his helmet behind and a white sash knotted at the waist."},
  {"Ps0022_050",  // Black Frost
        "A small, round snow sprite turned jet black, a big ball of a head on a pudgy little body. A deep purple "
        "jester's hood with two pointed cat-ear peaks hugs his head, its long tail kinked into a zigzag behind him "
        "and a yellow horned crescent on the front. His face has slanted red eyes and a huge red grin with two "
        "white fangs. A collar of jagged purple points sits at his neck, his arms are ragged black flaps like torn "
        "wings, and he stands in purple boots with gold cuffs and curling toes."},
  {"Ps0022_060",  // Jatayu
        "A great crimson vulture with huge wings spread wide, his long, bare red neck thrust straight out ahead of "
        "a hunched body, a thick ruff of grey-white plumes at its base. His hooked tan beak and bright blue eye sit "
        "under a dark bronze helmet with a pointed dome and two curved horns, heavy gold pendants hanging from it, "
        "each ending in a ribbed crimson tassel. He stands on scaly tan legs with sharp talons, and an extremely "
        "long, thin, segmented tail trails far behind."},
  {"Ps0022_070",  // Jack Frost
        "A small, round snow sprite about knee high, snowy white all over, with a big ball of a head on a pudgy "
        "little belly. A royal-blue jester's hood with two pointed cat-ear peaks hugs his head, its long tail "
        "kinked into a zigzag behind him and a yellow oval on the front. His face has big black oval eyes and a "
        "huge open grin with two little white fangs. A collar of blue points rings his neck, his arms end in soft "
        "mitten hands, and he stands in chunky blue boots with yellow cuffs."},
  {"Ps0022_080",  // Jack-o'-Lantern
        "A pumpkin-headed spook with no body at all, just a round orange jack-o'-lantern floating above a billowing "
        "dark blue cloak that flaps open over empty air. Its carved face burns with two glowing red-white eyes over "
        "a small triangle nose and a wide, jagged grin. A floppy teal witch's hat with a white band and a long bent "
        "tip sits low on its head. The cloak is tied at the neck by a cord ending in two white pom-poms, and a "
        "single white-gloved hand holds up an old iron lantern with a glowing yellow glass."},
  {"Ps0022_090",  // Chi You
        "A towering man with bright green skin and six muscular arms, bristling with a weapon in nearly every "
        "hand. His head is a bull's, with long curved black horns, a fanged snout and small blue eyes under a white "
        "helmet with a pink crest. A scalloped mantle of white and pink plates spreads over his shoulders above a "
        "long red quilted tabard marked with a black character on a yellow disc. He wields a spear, a halberd, a "
        "golden axe and a gold gong trailing ribbons, and a shield painted with a snarling face hangs on his back."},
  {"Ps0022_100",  // Silky
        "A slender woman with pale mint-green skin and long green hair that drifts out behind her in loose, "
        "wavering strands like weed in a stream. A neat white kerchief covers her head and falls to her shoulders, "
        "framing amber eyes and a still face. She wears a long burnt-orange gown cut off the shoulder, its fitted "
        "bodice laced down the front with curling black scrollwork that is echoed at the cuffs, the full skirt "
        "sweeping to the floor in a wide bell edged in dark trim."},
  {"Ps0023_000",  // Scathach
        "A pale woman crouching low with her knees spread wide, almost swallowed by an enormous black cloak that "
        "falls in a vast cone to the ground, open at the front just enough to show her. A tall black hat with a "
        "brown band and silver clasps shades a ghost-white face with half-lidded orange eyes, pink lips and a red "
        "rose painted on one cheek. Green and teal rings circle her throat. A ridged black bustier moulded into "
        "cones covers her breasts; a silver Celtic cross hangs from it onto her bare belly, bare past the navel to "
        "a V-shaped black brief between bare white thighs held wide apart."},
  {"Ps0023_010",  // Skadi
        "A tall, slender woman, naked from head to foot, her whole body a smooth, featureless jet black: small "
        "breasts with no nipples, a narrow waist, a crotch smooth like a doll's and long bare legs, all in view "
        "through the open front of her cape. Only her red eyes, ringed in red lines, and red lips stand out on her "
        "face, and her silver-white hair sweeps up into two tall plumes like horns. Two gold collar pieces stand on "
        "her shoulders, pleated below and topped with openwork like crowns, and from them a vast cape falls to the "
        "ground, forest green inside and woven outside in gold and black chevrons."},
  {"Ps0023_020",  // Suzaku
        "A crimson phoenix hanging in the air with its wings flung wide and up, its long neck held high above a "
        "fluffy pink breast. A soft white crest and a spray of pink feathers top its head, with a small golden beak "
        "and blue eyes. Behind it a huge fan of red plumes rises like a peacock's, each tipped with a gold eye, "
        "among curling black spikes like thorns. Below, five long streamers hang almost to the ground, blue, white, "
        "black, red and gold, each ending in a feathered eye."},
  {"Ps0023_030",  // ?
        "A tall, wiry man with dusky purple skin sitting cross-legged in midair, his face hidden behind a long, "
        "straight curtain of silver-white hair that falls to his chest. A towering silver crown of twisted, "
        "branching spikes rises from his head like dead branches. He is naked, his muscled body smooth at the "
        "crotch with nothing modelled, a thin red band round one upper arm. A necklace of curved golden fangs "
        "around a turquoise-studded disc hangs at his throat, and a long, stiff cape, charcoal speckled with blood "
        "red, falls from one shoulder behind him. One hand holds out a long black sword barbed along its edge like "
        "a thorn branch."},
  {"Ps0023_040",  // Slime
        "A lumpy mound of green sludge about waist high, slumped on the floor and running down its own sides in "
        "thick ridges and drips like melting wax. Yellow blotches mottle its slick surface, pooling thickest over "
        "its rounded top, and it is pitted all over with little dark holes. Two round, glossy red eyes bulge from "
        "deep sockets near the top, and below them gapes a wide black mouth with a heavy, sagging lower lip. It has "
        "no limbs at all."},
  {"Ps0023_050",  // Surt
        "A towering, gaunt giant with charcoal-grey skin striped all over in ragged dark red bands, like streaks of "
        "embers across his body. His long, narrow head rises straight up into a flat-topped column like a tall fez, "
        "with narrow glowing yellow eyes under a heavy scowl, a hooked nose and a small stub of beard on his chin. "
        "He is naked, lean but hard with muscle, long-armed and barefoot, his crotch smooth with nothing modelled. "
        "In one hand he grips a very long, thin dark red sword with an orange and black patterned hilt."},
  {"Ps0024_000",  // Qitian Dasheng
        "A wiry old ape in the robes of a court sage, riding a puffy white swirl of cloud with a long red staff "
        "capped in gold nearby. His wrinkled brown face is split by a wide grin of clenched teeth, with blue eyes, "
        "pointed ears and a great white mane and beard. A tall red official's hat banded in gold sits on his head, "
        "a tasselled rod laid across its crown. His crimson robe has enormous bell sleeves trimmed in orange-gold, "
        "wrapped over a blue under-robe and cinched with a gold-buckled belt."},
  {"Ps0024_010",  // Seiryu
        "An enormous Eastern dragon, its body a tremendously long, thin serpent of dark navy scales stretched out "
        "far behind it, a row of yellow-green spines down its back and small clawed feet along its length. The head "
        "faces you: a shaggy mane of dark green fur flaring like a lion's ruff, two branching tan antlers, long "
        "green whiskers trailing from the snout, yellow-orange eyes under a scowling brow and a gaping red mouth of "
        "fangs. Big hooked tan talons spread at either side of its face."},
  {"Ps0024_020",  // Setanta
        "A boy with a neat black bowl cut and grey-blue eyes looking out over a long sky-blue tartan scarf, crossed "
        "with green and pink lines, wound up over his nose. Its two ends hang down his chest to his waist, each "
        "finished with a carved wooden medallion and a fringe of tassels. He wears quilted white padded armour with "
        "big puffed shoulders and a polished steel breastplate, blue tartan sleeves and breeches, tall white "
        "quilted boots and a plain brown cape. He carries a long steel-tipped spear and a pair of slender wooden "
        "staves."},
  {"Ps0024_030",  // Seth
        "A huge, sleek black dragon hunched forward with its long neck bent low, so its narrow head hangs down and "
        "looks up from beneath vast wings held high and wide like a canopy. Its whole body is dark charcoal with a "
        "faint purple sheen, the wings' leading edges studded with small hooked claws, and smaller spiked fins jut "
        "from its flanks. The head bristles with a crown of backswept spikes, with small green eyes and a mouth "
        "lined in red. Its lean body hovers with clawed hind legs bent beneath it, and a long, whip-like tail "
        "trails far behind, ridged its whole length with jagged spines."},
  {"Ps0025_000",  // Zouchouten
        "A broad-shouldered man with green skin, standing square in steel-blue armour beside a tall golden trident "
        "that towers over him. His face is set in a scowl, heavy brows drawn down over pale eyes and a thin "
        "moustache drooping at the corners, his black hair tied up in a topknot under a small blue crown. Rounded "
        "black plates cover his chest, his blue shoulder guards are moulded into snarling beast faces, and a thick "
        "white rope sash is knotted over layered black lamellar skirts, with white sleeves and blue leggings."},
  {"Ps0025_010",  // Throne
        "A slender figure standing inside a great stone wheel. Its deep navy hood frames a dark brown face, smooth "
        "and mask-like, with faintly glowing red eyes, and its robe of glossy dark blue falls in a layered cape "
        "over the shoulders and in wide sleeves to bare feet. Around it rises the wheel, weathered grey stone "
        "taller than a person, six spokes meeting at a hub behind its back and six round amber lamps glowing around "
        "the rim."},
  {"Ps0031_000",  // Dakini
        "A slender, golden-skinned woman with a curved silver sword in each hand. Her crown is a row of five small "
        "skull-faced heads under golden domed finials, flanked by fin-shaped golden plates, over black hair in a "
        "bun; her red-lidded eyes are painted with blue stripes beneath, with a red mark on her brow and gold disc "
        "earrings. A sleeveless green top covers her breasts and ends just below them, leaving her belly bare to a "
        "knee-length dusky pink skirt low on her hips, slit at the front over a cream underlayer, two more skull "
        "heads at her hips. Red beads loop her throat, arms, skirt and ankles."},
  {"Ps0031_010",  // ?
        "A skeleton in monk's robes sitting cross-legged on the ground, nothing showing of it but a grinning skull "
        "and bony hands. A tall, pointed ochre hat bound with a green band and three silver discs towers over the "
        "skull, long green cloths hanging down beside the face. His voluminous gold-ochre robe spreads out at the "
        "sleeves into great flaring wings, over a green under-robe crossed with a dark lattice. In his hands he "
        "holds out a string of red prayer beads and a small golden ritual bell."},
  {"Ps0031_020",  // Take-Mikazuchi
        "A lean young man with reddish-brown skin, standing straight in plain white, a long black scabbard thrust "
        "through his belt and a golden sword lying at his feet. His black hair is looped into two bunches at the "
        "sides of his head in the ancient style, tied with a blue headband above narrowed amber eyes and a "
        "tight-lipped frown. Teal curved jewels hang from his ears and on a necklace of dark beads. His white tunic "
        "fastens with small ties over full trousers bound below the knee, with blue shoes and a gold and blue apron "
        "panel."},
  {"Ps0031_030",  // Take-Minakata
        "A hulking figure with no arms, standing with his head hung forward, his chest bound tight in a crisscross "
        "harness of thick hemp rope. His green ogre's face is craggy and scowling, with small tusks jutting up from "
        "the lower jaw, and two pale horns curve down from his hairline across his glowing red eyes. His black hair "
        "is tied in loops at the sides, curved gold jewels hanging from his ears on red cords. Dark round guards "
        "cap the stumps of his shoulders. He wears a white tunic and trousers, a navy striped sash, red cords below "
        "the knee and dark shin guards, his green feet bare."},
  {"Ps0031_040",  // Tam Lin
        "A tall, slim knight with an elfin face, long straight silver-white hair falling past his shoulders and "
        "blue eyes, a teal circlet set with a diamond-shaped gem on his brow and a small ring in one pointed ear. "
        "His sleek teal plate armour is edged in silver piping, with a high stand-up collar, flared shoulder guards "
        "and tall teal and black boots, over a skirt of black mail, his hands in black clawed gauntlets. A long "
        "white cloak hangs to his heels, and he holds a thin black spear."},
  {"Ps0032_000",  // Chernobog
        "A tall, gaunt figure that is a single column of glossy black robe flaring to the ground, a red sunburst "
        "glowing on its chest. Its face is a pale blue skull grinning under an enormous flat, round purple hat like "
        "a mushroom cap, its underside ribbed with gills. One hand holds a long, straight silver sword upright "
        "before it, the jewelled guard at its fist. Around the hem of its robe sprout slender teal stalks topped "
        "with little purple caps."},
  {"Ps0034_000",  // Dionysus
        "A lithe young man painted from head to toe in a swirl of green, blue, yellow and orange waves that runs "
        "over his face, a blue band across his mouth and nose like a mask. Spiky silver-white hair crowns long, "
        "wavy brown locks. He wears only a tiny white thong, its strings high over his hips, a small smooth pouch "
        "at the front and a narrow strip between his bare, painted buttocks, plus white gloves and boots. A crimson "
        "cloth thrown over one shoulder spills far past his feet, and a twisted wooden staff topped with a silver "
        "pine cone hangs across him on a cord."},
  {"Ps0034_010",  // Titania
        "A tall, slender fairy woman standing barefoot, long wavy golden hair falling over her shoulders to her "
        "waist and a pink lily tucked behind one pointed ear. She has teal eyes and soft pink lips above a green "
        "choker. Her forest-green gown has a low scoop neck that shows the top of her cleavage, a pointed shoulder "
        "capelet and long sleeves, its wide bell skirt reaching mid-calf and worked with golden zigzags like "
        "running flames, and a thin chain rings one ankle. Four tall, translucent wings of pale lilac and blue, "
        "veined like a dragonfly's, rise behind her."},
  {"Ps0034_020",  // Decarabia
        "A five-pointed star about the height of a person, with a single great eye at its centre. Its front is a "
        "mottled rusty orange-red and nearly flat, a faint crease running out along each point, while its back is "
        "cold blue-grey stone rising to a low peak at the centre, ridged in lines that run out along each point. "
        "The eye is violet with a white gleam, rimmed in black, and short black stalks tipped with dots sprout "
        "around its lower edge like lashes."},
  {"Ps0035_000",  // Thoth
        "A lean white baboon sitting on top of a huge closed book stood on its end, knees bent over its front edge "
        "and feet hanging down its cover, a long thin tail held straight out behind. His black, long-muzzled face "
        "juts from a vast round ruff of white fur, chin raised, yellow eyes narrowed and teeth bared, and a golden "
        "disc rests in a golden crescent moon on his crown. A broad Egyptian collar of teal and black, dotted with "
        "gold diamonds, covers his chest; from behind, two swollen pink pads show on his bare rump. The book bears "
        "hieroglyphs and a painted eye."},
  {"Ps0035_010",  // Thor
        "A towering, muscled giant with deep brown skin banded with black knotwork tattoos on his arms and thighs. "
        "His head is shut inside a gold helmet with a spiked crest and a closed faceplate with glowing blue eye "
        "slits, and long black hair falls from beneath it down his chest. A gold vest of overlapping scales covers "
        "his chest and belly, leaving his shoulders and arms bare, and ends at white briefs cut high over the hips, "
        "his thighs bare below. White cuffs wrap his forearms and boot tops, and a white cowl and black-lined cloak "
        "hang from his shoulders. One fist holds a heavy, blocky grey hammer."},
  {"Ps0035_020",  // Dominion
        "A tall, slender angel standing very straight, pale and long-faced, with a wild mane of dark blue hair and "
        "green eyes. A ring of white parchment marked in dotted script circles behind his head and streams out to "
        "one side. Broad wings of grey-brown feathers rise from his back. He wears a long white robe, a brown cape "
        "and sash trimmed with gold key patterns, a silver belt set with red stones and a crimson cloak. One hand "
        "holds black balance scales, the other a blue book."},
  {"Ps0035_030",  // Trumpeter
        "A skeletal angel floating upright in long, twisting pale grey robes that trail away to nothing where its "
        "feet should be, great grey wings drooping behind it. Its head is a grinning bone-white skull with stiff "
        "golden curls rolled at each side like a judge's wig, under a tall black and gold checkered cap. A black "
        "stole patterned with white clovers and pointed triangles runs down its chest, a long black bar across its "
        "shoulders like a yoke. It carries a golden trumpet topped with a small red bird bearing one blue eye."},
  {"Ps0041_000",  // Naga
        "A slim man above the waist and a long snake below, his tail stretching far out behind him along the "
        "ground. His skin is smooth pale blue-grey, the tail streaked with magenta down its back and a small bell "
        "tied to its tip. Long black hair rises in a topknot and falls in two tied tails over his chest, under a "
        "silver tiara with a green gem, and a yellow sash crosses his bare chest. He carries a slim silver spear "
        "and a round steel shield marked with a coiled serpent."},
  {"Ps0041_010",  // Naga Raja
        "A lean man's torso rising from an immensely long snake's body that runs on and on beneath him, its tan "
        "scales banded with dark red. His head is framed by a great fan of golden spines like a cobra's spread "
        "hood, shading a narrow, expressionless face. A black spiked emblem marks his bare chest below a necklace "
        "of orange teeth, his arms are sheathed in gold scales ending in claws, and a sheer white stole loops over "
        "his shoulders and streams away. He holds a golden spear trailing a red tassel."},
  {"Ps0041_020",  // Narcissus
        "A slender, pale young man standing barefoot in a tuft of bright green grass among nodding white daffodils, "
        "more of the same flowers growing straight out of the crown of his head on green stems. Long, wavy golden "
        "hair spills past his waist and falls across one blue eye, locks hanging down either side of his chest. He "
        "is naked but for a length of deep crimson silk wrapped low around his hips like a very short skirt, "
        "covering his crotch and buttocks to the tops of his thighs, its long end streaming out behind him. His "
        "chest is smooth, no nipples drawn. His face is tilted down, eyes lowered."},
  {"Ps0042_000",  // Nidhoggr
        "An immensely long, low worm lying flat along the ground, a smooth tube of pale teal hide veined with "
        "jagged violet lines that tapers behind it to a needle-thin tail. It has no eyes: its blunt front end is a "
        "single round, gaping mouth ringed with big, square, human-looking teeth around a pink tongue. Near the "
        "head two thick, flipper-like arms with flat, fingered hands sprawl out to the sides, a row of pale knobs "
        "runs along each flank and its underside is dark ribbed red."},
  {"Ps0042_010",  // Nigi Mitama
        "A plump teardrop of smooth, glossy teal, about the size of a person's chest, with no limbs at all, its "
        "pointed tip curling up and over to one side like a curl of water or a comma-shaped jewel. On its round "
        "front sits a simple face: eyes closed in upturned crescents under arched brows, a small rounded nose and a "
        "wide smile showing a sliver of white teeth."},
  {"Ps0044_000",  // Neko Shogun
        "A small, round black cat standing upright on short legs in full samurai armour. Big yellow-green eyes peer "
        "from under a black and gold helmet with gold crescents, pink-lined ears poking through and a flaming red "
        "plume on top. Two tall red war banners rise from his back, one printed with a black paw print and one with "
        "a black cat's face. His pale teal armour is edged in gold and frilly white trim, with a cat-face badge and "
        "a red apron in front, and he grips a long black staff."},
  {"Ps0044_010",  // Nekomata
        "A tall, lean cat woman with long legs and a narrow waist, sheathed from neck to feet in a skin-tight black "
        "bodysuit, ribbed across the chest, that follows every line of her figure, smooth with no nipples or other "
        "detail modelled. Over it she wears a cropped, shaggy jacket of white fur, and her fingers end in black "
        "claws. Long, sleek brown hair falls over one shoulder and down her back between pointed black cat ears; "
        "slitted golden eyes look out over a black mask striped with white whiskers and showing two small fangs. A "
        "long, thin grey tail hangs to the ground behind her."},
  {"Ps0044_020",  // Nebiros
        "A gaunt, tall figure swallowed by a voluminous red hooded cloak that falls around him in a great diamond. "
        "Under the hood his face is painted as a skull, white with purple hollows, one eye rimmed in red, a gold "
        "chain hanging from a pointed ear. His thin purple body is painted with green bones like a costume "
        "skeleton, in red shorts and purple and white striped stockings. Beside him dangles his marionette, a small "
        "stick skeleton banded in pale green and yellow with a cat-eared mask for a head."},
  {"Ps0045_000",  // Norn
        "A great floating wreath of burnished gold, a thick ring of swirling, rippling metal like molten cloud "
        "around a perfectly round hole of pure black. Three women are sculpted into the ring, each with a single "
        "great golden wing, the three wings spaced around the rim like the spokes of a wheel. One sits on top, legs "
        "drawn up and long hair streaming, looking down with heavy-lidded eyes; the other two lie half sunk into "
        "the sides. Loose golden ribbons curl all around the rim."},
  {"Ps0051_000",  // Baal Zebul
        "A hulking, pot-bellied brute with smooth blue skin veined in purple, thick limbs and a huge round gut, his "
        "mouth gaping in a fanged roar under glaring red eyes and pointed ears. A wild black mane spills down his "
        "back from under a tiger-striped headband, and a necklace of small skulls and teeth rings his thick neck. A "
        "tiger pelt slung over one shoulder wraps his belly and hips to mid-thigh, leaving the other side of his "
        "chest bare, its nipple modelled, the beast's own head, blue-eyed and snarling, riding on his shoulder "
        "beside his face. He carries a long black club headed with a spiked skull."},
  {"Ps0051_010",  // Parvati
        "A tall, slender woman standing barefoot, with rose-pink hair coiled into two round buns like lotus buds "
        "and a long tail down her back. Magenta eyes and pink lips sit under a gold tiara with a blue jewel, a "
        "lavender veil sprinkled with gold falling from a small white cap over her shoulders. A fitted pink top "
        "hugs her bust above a broad gold collar; below a pink and gold sash she wears loose saffron trousers under "
        "a long pink overskirt open down the front. A pink lotus hangs from one hand."},
  {"Ps0051_020",  // High Pixie
        "A slender, grown-up fairy standing tall and straight, a spiky crest of icy blue hair standing straight up "
        "above pointed ears, silver hoop earrings, pale blue eyes and plum lips. Her outfit is half armour: a "
        "riveted steel collar and a breastplate moulded into two cups over her breasts, worn over a sleeveless "
        "purple leotard cut high at the hips, with dark charcoal leggings, long purple gloves and chunky purple "
        "boots. Her shoulders and upper back are bare. Four tall, pointed wings rise from her back, translucent "
        "turquoise and sea green."},
  {"Ps0051_030",  // Pazuzu
        "A tall, lean demon with a man's tan, sinewy body and the head of a snarling lion, four great tawny wings "
        "spread from his back, two reaching high above his head and two sweeping low past his knees. His blue eyes "
        "are narrowed and teeth bared inside a shaggy mane and beard of silvery white, and a crest of curved cream "
        "and gold plates rises over his skull like a helmet's comb. He is naked: a jagged stripe of rust-red "
        "feathers runs down his bare chest and belly and spreads into a patch over his crotch, with nothing "
        "modelled there, and his hands and bird-like feet end in claws."},
  {"Ps0051_040",  // Hanuman
        "A wiry, monkey-faced man, standing tall and bare-chested with his mouth wide open in a fanged roar, green "
        "eyes glaring above a long white beard. A tall golden helmet shaped like a temple spire sits on his head, a "
        "red jewel on its brow, and a broad golden collar of pointed wings set with teal gems spreads over his "
        "shoulders. Gold bands circle his arms and ankles. Below a red sash hangs a green apron worked with a "
        "golden swirl, flanked by long white streamers, and his long tail hangs to the ground. He holds a curved "
        "scimitar."},
  {"Ps0051_050",  // Baphomet
        "A sooty black goat-headed figure sitting cross-legged in the air, shaggy goat legs crossed at the shins "
        "and hooves tucked under, two vast wings of dark brown-black feathers spread wide behind it. Its long "
        "goat's face glows with red eyes under two pairs of great ridged horns curling back and out around a "
        "pointed crest. A lank black mane hangs down the middle of its chest between a woman's bare breasts, each "
        "capped at the front in a smooth, glossy black dome, nothing else modelled. A white cloth wraps its hips "
        "like loose shorts, and at its belly sits a golden staff wound with twin serpents around a green orb."},
  {"Ps0051_060",  // Hariti
        "A tall, pale woman drifting upright in a long hooded robe of dusky rose-red, the hood rising to two small "
        "points like a cat's ears. Her face is pale, with blood-red eyes, red lips and a lock of dark hair across "
        "her brow. The robe clings to her slim figure and the smooth shape of her breasts, then opens into enormous "
        "trailing sleeves and a ragged hem, slit up the front to her upper thighs over bare legs. Just below her "
        "bare feet hangs a swaddled, hooded bundle of gold brocade, a dark opening where a baby's face would be, "
        "tied with a purple cord that trails far beneath it."},
  {"Ps0051_070",  // Barong
        "A long, low lion-beast in the style of a Balinese temple mask, built like a huge shaggy dog under a "
        "curtain of coarse cream-white hair that falls to the ground on every side, sturdy blue legs and paws "
        "showing beneath. Its face is a carved blue mask with bulging orange eyes, square white teeth and pink "
        "ears, framed in an ornate silver headdress studded with blue gems, with a long beard of dark green and "
        "blue strands. A silver spike crowns its head between two thin feelers, and its tail rises straight up as a "
        "tall silver pole topped with a spray of navy ribbons."},
  {"Ps0051_080",  // Power
        "An armoured angel standing rigid and square-shouldered, two huge wings of dark slate feathers rising "
        "behind him. His dusky violet face is shadowed, green eyes glaring from under a blood-red helmet that "
        "flares into two curling horns around a central spike. His red armour has a high ribbed collar, broad "
        "shoulder plates with gold rosettes and plated gauntlets and shins, belted in brown leather over a red and "
        "black checked skirt and a long grey-green tabard. He carries a long red spear and a red kite shield edged "
        "in gold, a black octopus sprawled across it."},
  {"Ps0052_000",  // Pixie
        "A tiny fairy, small enough to sit on a shoulder, with a bob of auburn hair curling at her cheeks, big "
        "rose-pink eyes, pointed ears and a small smile. She wears a sleeveless, high-necked royal blue leotard "
        "that leaves her shoulders and upper back bare, cut high over the hips in front and narrowing behind so the "
        "lower curves of her buttocks show. Long blue gloves and thigh-high blue boots leave her upper thighs bare, "
        "each topped with a black crisscross band that matches her choker. Two pairs of gauzy wings sprout from her "
        "back, sky-blue and teal marbled like water, their tips curling into pale green tendrils."},
  {"Ps0052_010",  // Pisaca
        "A gaunt, starved figure with a thin woman's frame, naked and standing on tiptoe on long, wasted legs, its "
        "skin leathery rust-brown and crossed with dark cracks like dried bark. Its head is a smooth, faceless bulb "
        "from which a long, thin stalk juts straight out to each side, each tipped with a single yellow eye. Where "
        "its face and chest should be, a huge mouth splits the body open from throat to groin, dark purple inside "
        "and lined down both edges with rows of curved ivory fangs; nothing else is modelled, and its buttocks are "
        "bare behind. Long, spidery arms end in dark claws."},
  {"Ps0052_020",  // Bishamonten
        "A broad, solid man planted squarely on both feet, deep red skin, gold eyes and a scowl under heavy brows, "
        "a thick black moustache curling at the tips. His black hair is pulled into a topknot capped with a small "
        "gold crest. He wears ornate olive-gold armour: a high flared collar, a studded breastplate, shoulder "
        "guards shaped like snarling lion heads, a scaled skirt and plated shins, with white sleeves and a thick "
        "white sash knotted at his waist. One red hand holds a small golden pagoda, the other a long golden rod."},
  {"Ps0052_030",  // Byakko
        "A colossal white tiger in mid-stride, head carried low beneath high, hunched shoulders, its snowy coat "
        "striped in crisp black. Ice-blue eyes glare from a broad scowling face, and its mouth hangs open in a "
        "snarl over long fangs. A great ruff of white fur sweeps back from its cheeks and chest in points like "
        "flames, and more flame-shaped tufts flare around its legs above heavy paws. Its tail is very long and "
        "thin, stretching out straight behind it to a pointed tip like a spear's."},
  {"Ps0053_000",  // Fortuna
        "A tall, long-legged woman standing barefoot, her waist replaced by a silver spoked wheel like a chariot's, "
        "open between the spokes. Long wavy hair of deep royal blue falls from under a small white hood, with amber "
        "eyes and a half-smile. A white high-necked halter, moulded smooth over her full breasts and ending just "
        "under them, bares her shoulders and arms. Below the wheel a short wrapped brown skirt over a dark red "
        "lining sits on her hips, ending at the tops of her thighs above long bare legs. Two long scarves loop "
        "around her in great arcs, one twisted brown and one gauzy white."},
  {"Ps0053_010",  // Forneus
        "A huge, flat fish-demon gliding low over the ground, part manta ray and part shark, its body spreading "
        "into vast thin fins that sweep far out to either side, a tall shark's dorsal fin rising behind and a "
        "whip-thin tail trailing away. Its hide is charcoal grey dappled with blue-black spots. From its back rises "
        "a squat stony head with narrow teal eyes, curved black horns and a silver crown set with green gems, while "
        "at the front edge of the body two small purple eyes sit above a wide mouth of jagged teeth."},
  {"Ps0053_020",  // Futsunushi
        "A lean, sinewy man standing straight and bare-chested, grey-green skin, glaring magenta eyes and a deep "
        "frown. Long straight violet hair falls past his shoulders from under a white headband marked with a black "
        "and white yin-yang, and a leather cord at his throat holds a curved purple jewel. Grey bandages bind his "
        "forearms, waist, loins and thighs, leaving his shins and feet bare. Behind him stands a tall flat rack of "
        "swords, dozens of slim verdigris-green blades upright side by side like a fence."},
  {"Ps0053_030",  // Flauros
        "A tall, lean leopard demon with no head above its shoulders: its scarlet leopard's face is set low in its "
        "chest, ice-blue eyes glaring over white jowls and bared fangs flanked by gold tusks. Its body is red fur "
        "spotted in black with a white belly. A high-shouldered black leather jacket studded with gold spikes "
        "covers its torso, its collar rising behind into two tall black columns, and between them stands a black "
        "and gold pillar topped by a tiny grinning blue demon face. Black gauntlets end in long gold claws."},
  {"Ps0053_040",  // Principality
        "A tall angel dressed in crusader armour, standing upright, two great wings of olive and green feathers "
        "rising behind him. His pale face is still, golden eyes looking out from under a silver helmet crowned with "
        "long spikes that burst outward like rays. A chainmail hood falls to his shoulders under a short teal "
        "capelet; he wears a royal blue tunic and a green surcoat hung with gold medallions over a long pale robe, "
        "a sword at his hip. He holds a long staff tipped with a golden cross."},
  {"Ps0054_000",  // Pale Rider
        "A hooded skeleton sitting upright on a pale horse. The rider's face is a bare, yellowed skull deep inside "
        "a black hood, and his black robe falls into enormous ragged sleeves and a tattered hem that hangs over the "
        "horse's flanks, bony gauntleted hands poking out. He carries a scythe on a long wooden shaft, its thin "
        "black blade sweeping in a long curve. The horse is ghostly grey-white, darkening toward its hooves, with "
        "pale blue eyes, a long wispy mane falling over its face and a ragged, smoky tail, harnessed in black "
        "straps."},
  {"Ps0054_010",  // Hecatoncheires
        "A hulking giant with smooth, mottled teal skin and the hard muscles of a statue, a fan of ten arms "
        "bursting from its shoulders and back, splayed in every direction, the topmost pair flung up high with "
        "fingers spread. Its head is a lumpy dome scattered with round, glassy blue eyes, and three gaping mouths "
        "full of big human teeth open on its face and sides. The main mouth is gagged: a gold chain runs through it "
        "and a heavy brass padlock is jammed between its teeth. It is naked, its groin smooth with nothing "
        "modelled."},
  {"Ps0054_020",  // Berith
        "An armoured knight on a blood-red warhorse. The rider is sealed head to toe in dark slate-teal plate: a "
        "visored helmet topped with a spike and flared crests, golden eyes glinting through the slit, rounded "
        "shoulder plates, spiked elbow guards, flanged gauntlets and a layered plate skirt. He carries a long "
        "golden lance with a barbed point. His horse is muscular and deep red, with a thick black mane, a long "
        "black tail, gold hooves and a dark leather saddle with silver stirrups."},
  {"Ps0054_030",  // Hell Biker
        "A grinning skull in black leather astride a long chrome chopper. Its head is a bare, bone-white skull with "
        "small fiery orange eyes, and a long red scarf at its throat streams out behind it like a flag. A black "
        "leather biker jacket with a wide collar and silver piping, black gloves, trousers and knee-high boots "
        "complete the outfit. The motorcycle is all stretched chrome: towering handlebars, a raked front fork, a "
        "round headlamp, an exposed engine and a pink fuel tank painted with a red heart struck by a yellow "
        "lightning bolt."},
  {"Ps0054_040",  // Beelzebub
        "A monstrous giant fly squatting hunched on crooked, thorny legs, its bloated, ribbed abdomen curling down "
        "and under it, its body clad in blue-black chitin edged with ragged spines. Huge glossy red compound eyes "
        "bulge beneath a gold helm striped in black like a tiger's hide, its brim sweeping up into horns. A long "
        "rust-red proboscis hangs above a necklace of small grey skulls, and one hooked claw clutches a bone "
        "sceptre tipped with a skull. Two tall, narrow wings stand up from its back, shimmering white, green and "
        "violet, each marked with a skull and crossbones."},
  {"Ps0054_050",  // Belphegor
        "A squat, brawny demon standing hunched with his head thrust forward and long arms hanging, deep purple "
        "skin, tall ridged horns curving up from his brow, pointed ears and a hooked nose over a wide grin of "
        "jagged teeth. Small red eyes glare from under a heavy scowl, and a scruffy grey beard spills over a black "
        "spiked collar. He is naked, his groin smooth with nothing modelled. His hands and lower legs are tan like "
        "worn leather gloves and boots, ending in purple claws, and a thin tail tipped with an arrowhead trails "
        "behind him. Right behind him stands a gleaming white toilet, its lid raised."},
  {"Ps0055_000",  // Houou
        "A long-legged crimson bird with its broad wings flung wide, built like a pheasant and leaning forward. "
        "From its head rises a tall golden plume rolled into spirals, like a flame frozen in metal. A spiky red "
        "crest rings a small gold beak and a bright blue eye, and a shaggy ruff of jade-green feathers covers its "
        "neck and breast. Its wings are slate blue in front, edged in red, and solid red behind. A short red tail "
        "and one very long, thin olive-gold tail trail far behind it, and gold legs end in hooked talons."},
  {"Ps0055_010",  // Horus
        "A great golden falcon in mid-swoop, wings raised high in a wide V and both feet thrust forward, talons "
        "open. Every feather is gold, from deep amber on its body to pale straw at the wing tips, and a long fanned "
        "tail hangs below it like a train. Its head is compact, a ruff of spiky feathers around a hooked pinkish "
        "beak and small blue eyes under a frowning brow. Its legs are scaled in rust red, ending in curved black "
        "claws."},
  {"Ps0055_020",  // White Rider
        "A crowned skeleton in a hooded black robe, sitting tall on a pale horse. A bare white skull grins from "
        "deep in the hood under a spiked gold crown, and the robe's wide sleeves and hem hang in tattered strips "
        "over the horse's flanks. A quiver of white-fletched arrows rides on his back, and a long, slender bow "
        "rests across the saddle. His mount is chalk white with a wild, straw-pale mane and tail, its whole hide "
        "covered in dozens of open blue eyes looking every way at once."},
  {"Ps0061_000",  // Mara
        "A huge green phallus leaning forward out of a brass war chariot, plainly a penis with a body. Its ribbed, "
        "veined shaft rises to a smooth, hooded dome of a head with a slit down its front, and just under the rim "
        "gapes a wide, wet pink mouth with a tongue lolling out. Long tapering green spines fan up and back from it "
        "like quills, and small clawed limbs reach out at its sides. The chariot is gleaming brass, a grinning "
        "skull on its front, coiled springs, big spoked wheels and curved silver blades jutting ahead."},
  {"Ps0061_010",  // ?
        "A pale woman with a bare white skull for a face, standing above a seven-headed red beast. The skull grins "
        "from under a blood-red veil that hangs down her back like a cloak, a gold band across her brow. Her "
        "low-cut red bodice with puffed sleeves bares the top of her pale cleavage, and below it billowing purple "
        "striped bloomers end at mid-thigh, her legs and feet bare but for jewelled anklets. Long purple gloves "
        "reach her elbows, and one hand holds out a golden goblet. Beneath her crouches the beast, red and spotted "
        "with black diamonds, bat wings spread, seven snarling horned heads each in a small gold crown."},
  {"Ps0061_020",  // Masakado
        "A man standing stiff and square in heavy samurai court robes, his face half lost in hair. A huge, "
        "wind-tossed mane of deep blue sweeps over one eye, and the face beneath is chalk white, painted "
        "kabuki-style with red streaks around glaring yellow eyes. His robes are burnished gold printed with thin "
        "rings, boxy at the shoulders over full white sleeves; a white panel at his waist bears a black crest of "
        "small circles around a larger one, and a long sword in a brown scabbard lies at his feet."},
  {"Ps0061_030",  // Mada
        "A burly four-armed demon standing before a great turquoise wheel, its head a tall, narrow purple dome like "
        "a mitre. Rows of orange flame strokes climb the dome, and near its base square teeth are bared in a "
        "grimace, framed by fat turquoise curls like tusks and whiskers. Its belly is purple streaked with orange, "
        "its chest, thick arms and legs black, dotted white and banded with white stripes; turquoise discs ring its "
        "wrists above clawed hands, and a flared turquoise frill circles its waist like a skirt."},
  {"Ps0061_040",  // Matador
        "A skeleton bullfighter standing tall and narrow-hipped, a slim curved sword in one white-gloved hand and a "
        "red cape hung from a rod in the other. A grinning white skull looks out from under a teal tricorn hat "
        "edged in gold braid. His suit of lights is a short teal jacket crusted with gold embroidery, big gold "
        "shoulder pads, rows of gold ornaments set with red jewels down the front, a white cravat pinned with a red "
        "stone, a red sash, tight white trousers striped in gold and tall teal boots."},
  {"Ps0062_000",  // Michael
        "A tall, broad-shouldered angel standing straight and barefoot, a long iron spear held level at his side. "
        "His skin is a fiery orange-red, his dark slate hair swept back from a square-jawed face with narrowed "
        "yellow-green eyes. A gold breastplate moulded to every muscle of his chest sits under ornate gold shoulder "
        "guards, with gold bands at wrists and ankles, and a long white skirt bordered in gold diamonds falls to "
        "his shins, slit up one side to the hip so that leg is bare. Huge wings arch up over his head, tan feathers "
        "in front and orange behind."},
  {"Ps0062_010",  // Mishaguji
        "A thin, chalk-white figure with a human body and no face, its head tipped back. The head is a smooth, "
        "ridged dome like a grub's, a single thin slit of a mouth across its tip, with black hair hanging beneath "
        "it to the shoulders. It is naked: a scaly mustard-yellow plate runs down its chest and belly to a groin "
        "that is smooth with nothing modelled. Red stripes edge its arms and sides, and its forearms and shins turn "
        "pink, veined white, ending in clawed hands and feet. A long ridged tail tapers behind it, and it carries a "
        "rough, pinkish spear."},
  {"Ps0062_020",  // Mitra
        "A lean, crimson-skinned man with the head of a lion, naked and wound from chest to ankles in the coils of "
        "a great snake. His lion's face is red, with blue eyes, a thick, curling dark brown mane and a full beard. "
        "The snake, banded orange and black, winds around him again and again, his smooth crotch and bare buttocks "
        "showing between the coils with nothing modelled, then climbs his back so its dark head rears straight up "
        "behind his own, a red tongue out above his crown. Two pairs of translucent rose-red feathered wings rise "
        "from his back, and a hooked dark sickle hangs in each hand."},
  {"Ps0062_030",  // Mithras
        "A slim young man rising bare-chested from a great black boulder, sunk in it to the waist. His skin is pale "
        "lavender-grey, his face fine-featured with red eyes, and long golden hair tumbles past his chest in heavy "
        "corkscrew ringlets under a small crested gold helmet. A gold guard caps one upper arm, and one hand holds "
        "a slim blade. The boulder is rough and pitted, carved all over with golden zodiac signs, and a smooth pink "
        "crystal wedge opens in its front and back where his body meets the stone."},
  {"Ps0064_000",  // Metatron
        "A towering angel with skin and armour like silver and marble, standing perfectly straight beneath two "
        "great wings. His skin is metallic grey, his golden hair swept back in waves, his face set with green eyes "
        "and a gold mark on the brow. Silver plate scrolled with gold covers his arms and legs; a white robe drapes "
        "from one shoulder, and a long white tabard falls to his shins, a tall gold cross down its front and back "
        "and ribbons trailing from a knotted sash. His pale grey wings rise high, their tips ending in dark round "
        "knobs."},
  {"Ps0064_010",  // Melchizedek
        "A tall armoured angel with no face at all, standing square and stiff. His head is a smooth gold helmet, "
        "blank and rounded, a single ridge running down its front to a beak-like point where a face should be. His "
        "muscled body is clad in vivid purple with a white panel down the chest and belly; ribbed gold gauntlets "
        "sheathe his forearms, huge segmented gold greaves his shins, and a spiked gold collar holds a round "
        "turquoise jewel at his breast. Behind him spread stiff grey wings of straight slats, like shutters."},
  {"Ps0065_000",  // Mokoi
        "A gangly green figure that looks whittled from a sapling, standing loose-limbed and slightly hunched. Its "
        "head is a tall block like a tree stump, sliced at a slant on top to show reddish growth rings, with two "
        "big round white eyes and a thin, flat red line of a mouth. Its body is dark green and cracked like wood "
        "grain, a small pot belly above a white cloth knotted loosely round its hips, its arms long and "
        "mitten-like, its legs straight as posts. One hand holds a red boomerang tipped in yellow."},
  {"Ps0065_010",  // Mothman
        "A tall, egg-shaped bundle of shaggy steel-blue fur balanced on two long, spindly dark legs with bird's "
        "feet, wings spread wide at its shoulders. Its round head has two glinting red eyes and a wide, flat black "
        "slot of a mouth, and two thin antennae curve up from it, each tipped with a little green and blue feathery "
        "fan. The wings are plain blue behind, but in front they blaze with big black-ringed eyespots on red and "
        "yellow, edged with dark green feathers. It stands stiff and straight-legged."},
  {"Ps0065_020",  // Mot
        "An upright coffin of weathered gold stone, two long, thin arms reaching out from holes in its sides. Its "
        "six-sided lid is carved like a temple relief: an eye shooting rays, a crescent moon and a sun, and below "
        "them a stiff, long-eared figure between spread wings above a coiling serpent, with lines of strange script "
        "at top and bottom. A single dark, curved horn juts up from the carved eye. The arms are scaled in purple "
        "netted with bright red veins, ending in clawed hands."},
  {"Ps0071_000",  // Yakshini
        "A tall, slender demoness with violet skin, bare-breasted, a curved sabre held low in each hand. Long, "
        "straight black hair falls down her front beside her breasts, not over them; the breasts are smooth, with "
        "no nipples modelled, and her flat belly shows a navel. Her face is sharp, with pointed ears, bright blue "
        "eyes and two small fangs, under a spiky gold headdress set with red jewels from which two long gold horns "
        "sweep up. Gold bands ring her upper arms, wrists and ankles, her feet are bare, and her only clothing is a "
        "short white skirt with red waves, hung with gold discs."},
  {"Ps0071_010",  // Yatagarasu
        "A big blue-black crow standing upright on three legs, wings spread wide. Its feathers are glossy and dark, "
        "sleek on its body and broad on its wings, with a long, tapering tail sweeping to the ground behind it. A "
        "heavy curved beak of dull grey horn juts from its face, and small red eyes sit under a heavy, lowered "
        "brow. Around its neck a black cord hangs a cluster of three fat red comma-shaped jewels against its "
        "breast, and its three scaly legs end in hooked claws."},
  {"Ps0071_020",  // Yamata-no-Orochi
        "An eight-headed serpent whose necks rise straight up from one low body like a grove of tall green columns, "
        "four on each side with a gap between. Each neck is scaled deep mossy green along the back and banded pale "
        "tan down the ribbed belly, thick at the base and tapering high above to a narrow snake's head with small "
        "icy blue eyes; several of the heads gape open to show their dark throats. A long, heavy green tail runs "
        "out behind along the ground."},
  {"Ps0072_000",  // Unicorn
        "A slender unicorn standing square on four long legs, head held high and its horn tilted forward like a "
        "lance. Its coat is a pale silvery lavender-white, smooth over a fine-boned, well-muscled body, and each "
        "hoof is capped in gold. The horn is long, spiralled and golden, rising from a shaggy, windswept mane of "
        "pale silver-green, and a tail of the same colour streams straight out behind. Its face is narrow, with "
        "pointed ears and small red eyes."},
  {"Ps0072_010",  // Yurlungur
        "A very long, thin serpent, a smooth tube of a body many times longer than a person is tall and no thicker "
        "than an arm. Its colours run through the whole rainbow along its length, from magenta and violet through "
        "sky blue, green and yellow to deep red and back to pink, and all along it run bold black bars and squared "
        "spirals like painted designs. Its head is blunt and rounded, a deep purple, with two small round gold eyes "
        "set wide apart."},
  {"Ps0081_000",  // Rakshasa
        "A lean, sinewy demon, his muscled body a deep reddish pink wrapped in spiralling pale pink bands, "
        "like ribbons from neck to ankles. His face is a hard, helmet-like mask: a ridged brow striped in pale "
        "pink, pointed ears and a downturned mouth, with two long, thin red horns sweeping up high above it like "
        "antennae. Long straight black hair falls past his shoulders. A broad black sash with a round gold boss "
        "cinches his waist, black panels hanging in front, and a thin straight sword rests in each hand."},
  {"Ps0081_010",  // Lakshmi
        "A slim woman floating on pointed toes, a ribbon of sheer golden silk arching high over her head and "
        "trailing out to both sides. Her honey-blonde hair is sculpted into rolled curls under a small silver tiara "
        "with a blue jewel, and her face has pale turquoise eyes, teal lips and a gold mark on her brow. A wide "
        "silver collar and red beads circle her neck above a short pale blue top that bares her midriff, under an "
        "open black vest; loose pale blue trousers gather at her bare ankles beneath a panelled black overskirt."},
  {"Ps0081_020",  // Lachesis
        "A slim woman standing straight and still inside a stiff grey mantle that flares from her shoulders to her "
        "hips like a box, woven of interlocking metal links and open down the front. Beneath it a ribbed crimson "
        "bodysuit covers her from throat to ankles. Her pale, mask-like face has golden eyes and no expression, "
        "framed by a big golden bob with a lilac puff at each side, and a braided gold band rings her head and "
        "loops up into a handle like a basket's. A long, thin measuring rod floats level at her waist."},
  {"Ps0081_030",  // Raphael
        "A tall angel standing straight, a long sword with a gold hilt in one hand. His skin is pale lavender, his "
        "spiky golden hair swept high and back, his sharp face set with narrow green eyes looking straight ahead. "
        "He wears close-fitting royal blue armour with a ribbed high collar, rounded shoulder plates and greaves, a "
        "white sash across his chest from a gold clasp at one shoulder, and a long white tabard marked with gold "
        "crosses. Big wings spread from his back, pale blue-grey in front and deep violet behind."},
  {"Ps0081_040",  // Lamia
        "A woman above the hips and a serpent below, her body rising from a red snake's tail many times her own "
        "height. From the waist up she is slender and bare-breasted, her small breasts smooth with no nipples "
        "modelled; long, wavy blue-black hair falls over her shoulders and down beside them to her ribs. She has "
        "pointed ears, blue eyes and a slight smile. A gold collar with blue jewels circles her throat, and gold "
        "bands ring her upper arms and wrists. The tail is scaled in rich red with dark swirls along its back and a "
        "ridged brown belly, tapering to a fine point."},
  {"Ps0081_050",  // Rangda
        "A red-skinned woman buried in a vast, spiky black mane that bursts around her head and pours down behind "
        "her past her waist. Her face has bulging blue eyes, curved white tusks and a bundle of green sticks "
        "clenched in her teeth. Her round bare breasts are painted pink, each ringed by a black swirl, with no "
        "nipples modelled, under a gold collar. Her long red arms end in enormous, needle-thin claws. At her waist "
        "hangs a gold demon mask with red eyes, dropping a long red, yellow and black chequered panel like a "
        "tongue, flanked by strings of black and red lanterns ending in gold hooks."},
  {"Ps0082_000",  // Leanan Sidhe
        "A tall, slender, pale woman in a long, clinging, sleeveless violet-black gown. Its stiff collar flares up "
        "behind her neck, and its neckline plunges in a narrow V to just below her breasts, baring their inner "
        "curves and the middle of her chest; its edges cover the rest. A slit runs up the skirt to the knee, and "
        "her feet are bare. Straight blonde hair, held back by a dark band, falls down her back past her heels to "
        "the floor. Her face is sharp, with pointed ears, red eyes and dark red lips. She holds a thin silver rod "
        "and a small silver ring on a handle."},
  {"Ps0082_010",  // Lilith
        "A slender, chalk-white woman, a huge brown python draped around her neck and hanging past her knees, its "
        "head resting low on her belly just above her crotch, red tongue out. Her only covering is grey and black "
        "snakeskin wound round her in strips: a band across the lower half of her breasts that covers the nipples "
        "and leaves the upper curves bare, a scaled collar, a patch over her crotch and buttocks, coils down her "
        "arms and legs, and a patch over one side of her face. Her black hair is swept up and back in a sleek "
        "crest, her eyes gold above dark lips."},
  {"Ps0082_020",  // Lilim
        "A lithe demon woman with smooth tan skin, black hair to her shoulders, pointed ears, blue eyes and full "
        "pink lips. A tiny cropped white jacket with short sleeves is zipped only at its high collar and hangs "
        "open: its edges cover the outer half of each breast, leaving the inner curves and the middle of her chest "
        "bare, and it ends at her ribs. Her belly is bare above low white hot pants with a broad belt and a round "
        "silver buckle. White gloves, bare legs and feet, a dark tattoo on one thigh. Plum-red bat wings spread "
        "from her back, and a thin tail ends in an arrowhead."},
  {"Ps0083_000",  // Lucifer
        "A towering fallen angel hanging in the air, legs together and feet pointed down, clawed hands splayed "
        "inside a great spread of six bat wings. His body is dark blue-green and ribbed with sinew, and long, "
        "ridged ivory horns curl up from his brow like a ram's. Wild golden hair falls about a scowling face with "
        "red eyes. The wings fan out in three pairs, dark teal outside and blood red within, veined like flesh, "
        "their joints hooked into claws. He is naked but for long ribbons of pale grey cloth that wind loosely "
        "round him, one across his groin, and drift above his head; no genitals show."},
  {"Ps0083_010",  // Helel
        "A slender, naked angel standing at the centre of six great white wings, three pairs fanning out on every "
        "side, softly tinged with lilac. His skin is pale and ashen, his chest flat and smooth, his face fine and "
        "androgynous with gold eyes, and long golden hair falls straight past his waist. Two thick, ridged grey "
        "horns curve out and up from his head like a ram's. A long ribbon of pale lavender-silver cloth spirals "
        "loosely round his body from chest to ankles, crossing his groin, which is smooth with no genitals, and "
        "streams up above his head."},
  {"Ps0084_000",  // Legion
        "A floating ball of fused crimson flesh about the size of a person, made of bald, bulging heads crushed "
        "together, every face screaming, mouths stretched wide over rows of square teeth, brows knotted over small "
        "yellow eyes. Veins and folds ripple across the purplish-red skin. Thick, ringed tendrils like fat worms "
        "reach out all round it, ending in pointed, diamond-shaped tips, more of them crawl over its surface "
        "between the faces, and a few hang down beneath it like dangling legs."},
  {"Ps0085_000",  // Loa
        "A giant human skull hanging in the air with a snake wound through it. The skull is pale bone with a few "
        "dark cracks across the crown, its eye sockets black and its grin full of big square teeth. A long, slender "
        "snake, dark green above and golden yellow beneath, coils over the crown, slips through one eye socket and "
        "around the jaw, and trails its tail below; its head rears out beside the other eye, red eyes glinting and "
        "jaws open on a purplish lining."},
  {"Ps0085_010",  // ?
        "A tall, slim figure in a skin-tight dark purple suit, huge purple-black bat wings rising behind him and "
        "curling over at the tips. His face is split down the middle, one half pale sea-green and the other dark "
        "brown with a green slash across the cheek; his eyes are closed, the corners of his lips turned up in a "
        "small smile. Straight blond hair falls to his shoulders behind, and two long locks hang down his front to "
        "his ankles. Square silver clasps fasten the suit down his chest, silver rings stack up his neck, and his "
        "boots curl up at the toes like a jester's."},
  {"Ps1001_010",  // Orpheus
        "A lean mechanical bard fused to a great lyre: its pale green arms curl up behind his shoulders to a "
        "shell-shaped crest above his head, and its blue strings run down his back. Ash-white hair falls over a "
        "dark grey face, one red eye glowing through it, with a pale blue band across his brow and a red scarf "
        "wound high at his throat. His body is teal plating with dotted speaker grilles on the chest and a round "
        "porthole in his belly; his limbs are puffy grey sleeves and stiff, pillar-like legs, like a marionette's."},
  {"Ps1001_011",  // Orpheus Telos
        "A lean mechanical bard fused to a great golden lyre: its arms curl up behind his shoulders to a "
        "shell-shaped crest above his head, and its gold strings run down his back. Golden hair falls over a pale "
        "grey face, one bright cyan eye shining through it, with a red band across his brow and a grey scarf at his "
        "throat. His body is glossy red plating piped in gold, a gold-rimmed porthole in his belly; his legs are "
        "stiff grey pillars, like a marionette's."},
  {"Ps1001_020",  // Io
        "A slender, slate-grey girl riding inside a huge bull's skull of ivory and black, sitting low in a padded "
        "orange seat set into its brow with her knees drawn up. Her eyes are closed, black tears streaking down "
        "from them, and her golden hair is braided up into a tall plume that curls above her head like a flame. She "
        "wears a loose salmon-pink blouse with fluttering sleeves and a gold choker; chains loop across her lap, "
        "and one runs straight out behind the skull. The skull is part machine, bolted and panelled in black, with "
        "two towering ridged horns and painted eyes ringed in black lashes."},
  {"Ps1001_030",  // Hermes
        "A slim, dark figure hanging upright in the air, toes pointed down, between two great golden wings that are "
        "not feathered but cut from metal into sweeping, lacy openwork studded with rivets. Its face is hidden "
        "behind a gold helmet with a black grilled visor, swept back into a long winged blade of silver and gold. "
        "It wears a fitted, high-collared bronze-brown coat whose long skirt is cut into jagged panels, gold trim "
        "at the collar, bronze gauntlets and tall bronze boots over black tights."},
  {"Ps1001_040",  // Polydeuces
        "A hulking, top-heavy giant with vast shoulders and bulging arms, his tiny head sunk so deep into his "
        "collar that only a blank pale face with two round, empty eyes peers out under a heavy blond fringe. Long "
        "golden hair pours down his back to his thighs. His pale teal bodysuit is criss-crossed with stitched cream "
        "straps, a vest of square silver plates armours his chest, and plated belts ring his hips and legs. One "
        "hand is red, the other forearm a huge grey syringe ending in a needle, and his legs taper to thin red "
        "points."},
  {"Ps1001_050",  // Penthesilea
        "A tall, slim woman, her face sealed inside a smooth teal-grey knight's helm with only a narrow eye slit, a "
        "tiny gold crown perched on top. A navy jacket with a high, flared collar hangs open over a teal steel "
        "corset pinched hard at the waist, riveted cups moulded over her breasts and a short flared plate for a "
        "skirt. Silver chains loop at her shoulders and a white lace cravat falls down her chest. Wide white cuffs "
        "flare at her wrists and atop black heeled boots over dark green stockings, and a slender gold-hilted sword "
        "lies at her feet."},
  {"Ps1001_060",  // Lucia
        "A woman rising from an enormous ball gown, its skirt a vast glossy dome of deep blue and teal, mottled "
        "like a night sky and netted in gold filigree spreading from a sunburst at its front. Rose-pink silk drapes "
        "the dome and pours out behind into a long train. Above it rise a slim pink corset, a black off-shoulder "
        "top and long pink sleeves frilled at the shoulder. Bandages wrap her whole head, leaving only a smooth "
        "blood-red face with parted lips, and a wild mane of ash-blonde hair streams out to both sides."},
  {"Ps1001_070",  // Palladion
        "A tall woman all in one teal like carved stone, gown, skin and face alike, her long skirt sweeping out in "
        "great rippling folds that swirl behind her. Her face is blank and still between two long braids. A teal "
        "helmet traced in gold, a small gold figure on its front, rises to a tall red horsehair crest, a black "
        "spearhead jutting straight up through its middle. A golden mantle of fish-scale plates covers her "
        "shoulders, a round sun face at its centre, a gold sash binds her waist, and wide fluted sleeves hang from "
        "her arms."},
  {"Ps1001_080",  // Nemesis
        "A tall, skeletal machine of dark slate-blue armour, angular and bony, its head a pointed spire and its "
        "legs tapering to two long stilt-like spikes. Two round orange eyes stare from its broad chest plate either "
        "side of a thin glowing blue seam running down its whole body. That seam is the edge of a huge dark wheel "
        "encircling it front to back like a gyroscope: a heavy gear ringed with blazing blue teeth, a zigzag of "
        "blue light and a thin gold ring inside, the body hung within it like a mechanism. Thin arms end in clawed "
        "fingers."},
  {"Ps1001_090",  // ?
        "A three-headed hound taller than a man, standing high on four long legs sheathed in engraved silver "
        "greaves that end not in paws but in trident points. Its heads are black with white muzzles and narrow "
        "yellow eyes, lips peeled back over red gums and teeth, each on a long blue neck guarded by an engraved "
        "silver collar plate, and heavy chains loop across its broad blue chest. Its lean body is black above and "
        "blue beneath, small ragged wings rise from its back, and a long, thin spiked tail juts straight out "
        "behind."},
  {"Ps1001_100",  // Castor
        "A hulking dark rider fused with his warhorse. Out of his chest juts the horse's head in grey barding, a "
        "long golden horn on its brow and loose reins trailing, while its black hindquarters and a heavy hoof kick "
        "out behind him below ragged dark plates. He is massive in a black bodysuit seamed with silver stitching, a "
        "vest of riveted grey steel squares and red straps buckled round his arms, his hands and feet a bare deep "
        "blue. His head is a small pale skull-like face sunk between his shoulders under a blond fringe, golden "
        "hair pouring down his back."},
  {"Ps1001_110",  // ?
        "An empty ball gown standing on its own, no woman inside. Where her body should be, a slender gold lattice "
        "like a little tower rises from a ring of cream roses on a fluted white bodice, and below a second band of "
        "roses the wide white skirt falls in gathered swags. Atop the tower perches a narrow crimson head with "
        "small hollow eyes, spreading two vast butterfly wings of glowing red stained glass, veined dark crimson, "
        "curling into spirals above and dripping into long thin trails below. Two long white arms in opera gloves "
        "float free at its sides, joined to nothing."},
  {"Ps1002_010",  // Messiah
        "A lean, pale figure before a towering slate-grey cross, its upright rising far above his head and its base "
        "spreading into great downswept wings of grey feathers, a white gloved hand lifted palm up at each wing's "
        "shoulder. His long limbs are bound in ribbed cream wrappings like grave bandages, a short teal top bares "
        "his ridged stomach, and a grey hood and scarf wrap his head and throat. Golden hair falls across a smooth "
        "white mask cracked down one side, one red eye showing. He holds a long black rod banded in grey."},
  {"Ps1002_020",  // ?
        "A winged woman in gold, black and enamel, her body ending at the waist in a gold spindle point so that she "
        "hovers, all wings and headdress. Two tall black horns curve up from her brow to cradle a great glossy red "
        "sun disc. Her face is pale and still under a white headdress, eyes ringed in violet, her slim black body "
        "laced with gold. Red and blue feathers cap her shoulders, a gold ring stands at each side, and her arms "
        "sweep out into long wings enamelled red and blue, edged in ivory."},
  {"Ps1002_030",  // ?
        "A slim, upright figure in glossy red, framed by two huge golden wings of riveted openwork, pierced and "
        "lacy as filigree, curving up around it like a gilded frame. Its head is a white beaked helmet with a black "
        "lattice visor and a red ball on the crest, sweeping back into a long silver and gold blade. A "
        "high-collared red coat pinstriped in gold flares into a short skirt of jagged panels over tall red boots, "
        "with red gauntlets and silver shoulder plates, and from one shoulder a third, blade-like wing juts "
        "straight back."},
  {"Ps1002_040",  // ?
        "A towering figure in white standing with his bare black feet on a small globe of the Earth. A tall white "
        "hood crowned with a silver laurel wreath frames a black face with glowing red eyes; a white scarf is "
        "knotted at his throat over a red-lined white cape. His chest opens like a lit shrine: in a glowing red "
        "niche sits a small dark man on a throne, legs crossed and chin on hand. Dark, muscular arms banded in "
        "silver jut from stacked shoulder plates, white scales skirt his waist, and a plain sword lies beside him."},
  {"Ps1002_050",  // ?
        "A woman in navy and gold. A bright red mask covers her eyes and hair, gold ram-like curls at each ear, "
        "above a pale face and closed lips. Her high-collared navy coat opens on a white cravat and a gold-ribbed "
        "navy corset that pinches her waist and moulds riveted cups over her breasts. Saw-toothed gold plates and "
        "steel spikes flare from her shoulders and hips, and a grey stone beast's face bares its fangs at her belt. "
        "A full navy skirt puffs out over a white petticoat above long, heeled dark green boots. A long, thin "
        "segmented whip lies straight on the floor at her feet, twice her height."},
  {"Ps1002_060",  // Juno
        "A towering woman rising from an enormous dome of a skirt, glossy deep blue netted in gold scrollwork that "
        "blooms into petals around a red panel, crimson silk draped over it and sweeping behind into a long train. "
        "Above a slim red corset, a black off-shoulder top and long red sleeves, her face is a white mask set with "
        "a cluster of orange almond-shaped eyes, framed by a frilled red and white bonnet and pale blue hair. "
        "Behind her shoulders spreads a broad fan of charcoal wings edged in red and set with peacock eyes in teal, "
        "blue and orange."},
  {"Ps1002_070",  // ?
        "A woman almost hidden behind a huge round shield of royal blue and gold, ringed with gold waves and worked "
        "with a face of red eyes and a downturned mouth. The shield rides on a long blue-and-gold lance, a gold "
        "spearhead at its tip and a round mirror at its other end. Above the rim show her blue-grey eyes, still "
        "face and long brown braids under a gold Greek helmet topped by a tiny sphinx and a tall red crest, a "
        "golden mantle of fish scales on her shoulders. Below, a white gown billows in deep folds where legs would "
        "be."},
  {"Ps1002_080",  // ?
        "A tall, spindly war machine in red-orange and black armour whose shoulders are two great black spheres, "
        "each held in a skeletal steel cage, studded with small orange-lit plates and marked on its outer face with "
        "bold orange zodiac signs: twins, lion, crab and more. Two broad silver bands cross in a great X over its "
        "chest, looping round both spheres like the paths of orbits. The body between is an angular orange block "
        "with no face; long thin arms hang from the spheres to clawed black hands, and its legs taper into orange "
        "spikes."},
  {"Ps1005_010",  // Thanatos
        "A tall, gaunt figure whose wings are coffins: eight black caskets fan out from its back like great "
        "feathers, chained together, each lid inlaid in blue with a pale carved figure lying shrouded. Its face is "
        "a white skull-like mask drawn into a sharp beak, a jagged grin of dark teeth beneath. A long, "
        "high-collared navy greatcoat studded with silver rivets flares around stick-thin legs of bone-white plate "
        "tipped in gold, red straps cross its chest, a gold buckle shines at its belt and a long black sword hangs "
        "at its hip. It stands upright."},
  {"Ps2001_010",  // Hypnos
        "A slender, bald, naked figure, smooth and sexless as a mannequin, its pale sea-green skin threaded all "
        "over with thin branching red veins. A dark grey sleep mask on a thin strap covers its eyes. From its back "
        "a cage of bright red ribs curves out and gathers into two long black arms, which end in huge ragged wings "
        "of torn charcoal feathers spreading far wider than the body is tall."},
  {"Ps2001_020",  // Moros
        "A tall, stilt-legged machine stacked from cones like a clock tower taken apart. Its head is a wide "
        "grey-steel cone turned point down, its rim engraved with numerals like a clock face and banded in teal, a "
        "thin white spire rising above a black strip of scrolling green digital lettering. Point meets point below "
        "it with a second funnel, hourglass fashion, narrowing to a spike between legs of ball joints and slim "
        "white shafts with flat feet. One arm is a single rod strung with white spheres, like a clock hand, ending "
        "in green prongs."},
  {"Ps2001_030",  // Medea
        "A tall, very slender woman, long-limbed and narrow-waisted, her body sheathed in matte black that clings "
        "to her breasts and hips; the breasts are smooth, with no nipples modelled. Her arms and long legs are "
        "glossy blood red, licked with gold flames at shoulders and thighs. A thin gold line runs from her throat "
        "down between her breasts to a gold heart ornament just above her crotch. Her face is hidden by a pale bone "
        "mask with curled ram's horns and narrow red eyes, and ropy straw-gold dreadlocks fall to her thighs. A "
        "wavy black dagger and a small gold chalice lie at her pointed feet."},
  {"Ps5001_010",  // Arsène
        "A tall, lean devil dressed as a gentleman, standing between two enormous wings of glossy black feathers "
        "with a violet sheen, spread wider than he is tall. A towering black top hat crowns a black and red mask "
        "whose long, sharp points sweep forward and out like a blade, over a white frilled cravat bunched at his "
        "throat beneath a fine gold chain. His fitted blood-red tailcoat opens on a black laced waistcoat, and red "
        "sleeves end in long black claws. His legs run into high red boots with black spurred heels like talons."},
  {"Ps5001_020",  // Captain Kidd
        "A skeleton pirate standing on the deck of a small black galleon that he rides like a raft, its hull "
        "broadside beneath his boots. A black tricorn hat edged in gold and marked with a skull and crossbones "
        "shades a grinning white skull with one glowing red eye. Two broad cutlasses cross in an X at his collar, "
        "framing his face, and grey belts cross his chest over a tight blue jacket with gold frogging, chains "
        "hanging from them to two anchors. His arms end in chunky black cannons with gold muzzles, and a tattered "
        "red and black coat streams behind."},
  {"Ps5001_030",  // Zorro
        "A hulking masked swordsman built like a cartoon strongman: a huge barrel chest and great rounded arms and "
        "shoulders, perched on thin, spindly legs. His tight black outfit is embroidered with silver vines and "
        "studded with rivets, cinched by a red sash and an ornate silver buckle shaped like a bold Z. His small "
        "head hides under a black hood and mask with sharp yellow eyes, framed by a tall, pointed white collar, and "
        "a wide-brimmed black hat and a sweeping black cape flare out behind him. In one big hand he holds a slim "
        "silver rapier."},
  {"Ps5001_040",  // Carmen
        "A curvaceous pink-skinned woman in a flamenco gown of tiered ruffles striped red, black and coral, the "
        "skirt swirling out to one side over red high heels. Its laced red and black corset opens in a deep V from "
        "her shoulders to just below her breasts, leaving her full breasts bare, smooth with no nipples modelled; a "
        "band of red roses rings her waist. Her face hides behind a dark speckled masquerade mask, a cigarette at "
        "her lips, black hair in two drill-curled bunches. From her lacy black gloves run thorny green vines, "
        "leashes to two small men in black suits with big pink hearts for heads."},
  {"Ps5001_050",  // Goemon
        "A figure in kabuki costume posed on a tall black and gold wooden clog, his robe's enormous winged sleeves "
        "spread wide like a stage curtain. A huge rope of twisted navy and white rises in two loops over his "
        "shoulders, and a dark purple cap tops a white kabuki face streaked with red and teal. The black sleeves "
        "are trimmed in teal and lined with pink leopard print, over a red cross-wrapped front, a black and white "
        "diamond-patterned undergarment and a yellow chequered sash knotted with red cord. He holds out a long "
        "white pipe painted with gold flowers."},
  {"Ps5001_060",  // Johanna
        "A heavy armoured motorcycle with no rider, low, long and broad. Its body is polished pale silver-blue "
        "steel in sharp, curving plates with fin-like flares, bulging side panels sweeping back over deep chrome "
        "engine blocks, and two fat treaded tyres on turbine-spoked wheels. Over the front wheel rises a tall crest "
        "of deep royal blue, swept back like a helmet's plume or a head of hair, with long silver handlebars "
        "spreading from behind it above a low black seat."},
  {"Ps5001_070",  // Milady
        "A woman who is almost all ballgown and has no head. Above a slim black corset moulded over her breasts, "
        "between puffed sleeves striped pink and red, rises only a stiff white fan-shaped collar with a teal ribbon "
        "at the throat and nothing inside it. The face is on the skirt instead: its vast hot-magenta bell is "
        "painted with shut, lashed eyes and smiling gold lips among gold lilies and vines, hemmed in pink ruffles "
        "and gold fringe and swagged with wine-red drapes. A pink frill shaped like a heart rings the corset's "
        "point, and a small dagger hangs from it."},
  {"Ps5001_080",  // Robin Hood
        "A broad, heavily muscled figure in sculpted white and silver armour trimmed in gold. A blue heart-shaped "
        "plate on his chest bears a bold gold and red emblem of two letters, R and H, above moulded abdominal "
        "plates, a red studded belt and a short fringed skirt. Gold epaulettes tipped with red spikes cap his "
        "shoulders, and his black helmet rises to a red crest between two swept gold wings. A long cape speckled "
        "blue and white streams behind him, and he carries a long golden arrow like a lance."},
  {"Ps5001_090",  // Cendrillon
        "A tall, slender woman in armour of cut glass, her long, slender legs sheathed in faceted royal and "
        "sky-blue crystal tapering to sharp gold points for feet. Her bodice is ice-blue crystal around a violet "
        "gem, her arms black and traced with cyan swirls. A black face with glowing cyan eyes and pink lips peeks "
        "from a blue hood under a gold visored helmet, crowned with a big pale cyan bow whose tails flare like "
        "little wings. Gold filigree rises behind her neck and flares at her hips, and a sheer white cape hangs "
        "behind like a petticoat."},
  {"Ps5002_010",  // Satanael
        "A towering winged figure amid six huge, ragged black bat wings, lined with dark feathers and barbed in "
        "gold, spread around him in tiers far wider than he is tall. His lean body is armoured in black and ash "
        "grey, fluted gold-trimmed plates over shoulders and hips, his gold-buttoned jacket crossed by a crimson "
        "sash to a gold star medal. His small head sits low between high shoulders, a gilded mask between two "
        "golden horns sweeping sideways. One clawed hand holds a long, needle-thin dark weapon with a gilded grip. "
        "He hangs in the air, wings spread."},
  {"Ps5002_020",  // Seiten Taisei
        "A stocky, muscular monkey-faced man standing on a round black storm cloud curled with spiral puffs, a "
        "yellow and red eye at one end, a dark wisp trailing from the other. His skin is black, his opera-style "
        "armour bright red, teal and gold, wrapped in crossed silver chains, over baggy red trousers. A thick red "
        "scarf bunches under his white monkey face, which wears green goggles, and a huge sunburst of golden spikes "
        "bursts up and back from his head. Golden streamers fly from his shoulders, and he carries a long red and "
        "black staff capped in gold."},
  {"Ps5002_030",  // Mercurius
        "A slim, long-legged figure in a skin-tight royal-blue jumpsuit quilted like scales, zipped down the front "
        "to a gold circle-and-cross symbol at the chest. A blue hood frames a black face mask crowned with two "
        "flaming red wing shapes that sweep up like horns. Big ribbed gold discs guard his shoulders, and his "
        "gauntlets and boots are scaled gold. Two great wings of layered blue, silver and sky-blue feathers sweep "
        "down from his shoulders to his heels like a long coat. Beside him floats a tall gold staff twined in "
        "spirals and topped with small wings."},
  {"Ps5002_040",  // Hecate
        "A gaunt woman's figure with no legs: her body narrows to a slim black stem that flares into a pedestal on "
        "the floor, like a candlestick. A tall cape of bat-like wings, red veined with black, hangs from her "
        "shoulders to a scalloped hem tipped with silver claws. Her small red face is crowned by huge black "
        "antler-like horns, and in their curve sit two enormous cat's eyes of blue and orange with slit pupils. "
        "Silver spikes guard her chest, and from a ring in each hand a long chain runs to a small fanged blue demon "
        "head."},
  {"Ps5002_050",  // Kamu Susano-o
        "A brawny man with bright blue skin covered in dark red tribal tattoos, a wild mane of white spikes "
        "bursting up around a gold mask with red eyes and two tall gold horns. A long red-and-gold patterned scarf "
        "wraps his throat and streams far out across both shoulders like a banner in the wind. A collar of jagged "
        "gilded plates rings his waist above a flared, studded skirt of black armour, loose black trousers and "
        "gold-cuffed boots. A huge, blocky black broadsword is slung diagonally across his hips, and he holds a "
        "slender black blade of linked segments."},
  {"Ps5002_060",  // Anat
        "A woman's figure built from a motorcycle, standing tall beside a second, riderless machine just like her. "
        "Her body is polished silver-blue steel panels, chrome pistons and black machinery, a wheel set at her back "
        "and her legs ending in gold claws. Her face is a blood-red woman's head between two great curving golden "
        "horns, a deep blue crest sweeping back like hair. A grinning red skull sits on her chest over a gold "
        "collar, and gold blades bristle from her shoulders and hands. Beside her the motorcycle raises the same "
        "blue crest."},
  {"Ps5002_070",  // Astarte
        "A slender, voluptuous woman with deep black skin rising waist-up from the crown of a gigantic floating "
        "skull, her arms angled down at her sides. She wears only gold: coiled gold cups over her full breasts, "
        "covering the nipples, a choker and stacked bangles, her long black hair streaming behind her under a huge "
        "golden crescent moon. The skull is enormous and bubble-round, printed all over with bright pink, purple "
        "and orange flowers, with big round green and yellow eyes under blue lashes, ringed at the jaw by sweeping "
        "gold bands and tapering to a black arrow-tipped spike."},
  {"Ps5002_080",  // Loki
        "A tall, slender figure covered head to toe in black and white stripes that swirl in clashing chevrons over "
        "a lean, armoured body. His head is a smooth black mask with a thin red mouth, crowned with two curling "
        "striped horns, and from it pour long, thick black braids tipped in red that hang to his knees. Thin gold "
        "chains loop across his chest, and he stands on gold high-heeled points. Beside him hangs a long "
        "greatsword, its blade blazing red-orange like a tongue of fire, its hilt black and jagged."},
  {"Ps5002_090",  // Vanadis
        "A tall, slender woman in deep scarlet, a great ring of dark brown and black feathers spreading from her "
        "hips and sweeping down like folded wings around long red-stockinged legs that end in sharp black points. A "
        "black hood hangs like a veil to her shoulders, and from it rise two tall, curved scarlet horns like a "
        "helmet's crest, framing a dark face with small golden eyes above a white ruff. Her fitted red bodice is "
        "laced with gold scrollwork and black heart-like patterns over her breasts, and a collar of red scales "
        "flares at her waist."},
  {"Ps5003_010",  // Izanagi
        "A tall, lean man standing straight and still in a long black greatcoat with a stand-up collar, its "
        "skirts falling to his shins, lined with blood red and fastened down a grey front with a silver zip and "
        "rows of buckles. His face is a smooth silver mask with narrow yellow eyes above a pale cloth, under a "
        "white headband with two short horn-like points, its long white tails streaming behind. Gold crests sit on "
        "his shoulders, black gloves end his sleeves, and grey-armoured legs taper to spikes. He grips a long, "
        "straight black sword with a white-bound hilt."},
  {"Ps5003_020",  // Magatsu-Izanagi
        "A tall, lean man in a long greatcoat of mottled blood red, its skirts falling to his shins over a "
        "black front fastened with rows of red buckles. His face is a dark red mask with narrow glowing yellow "
        "eyes, a red cloth hanging beneath it in drips, under a black band with two short horn-like points, its "
        "long black tails streaming behind. Black stripes run down his red sleeves to clawed red hands, and "
        "red-armoured legs taper to spikes. He grips a long, straight black sword edged in blood red."},
  {"Ps5003_030",  // Kaguya
        "A slim woman standing upright between two vast, flat wings spread level from her shoulders like the panels "
        "of a folding screen: glossy black framed in red, drawn with neon swirls of pink, yellow, green and cyan "
        "around red and white target discs, edged in rainbow bands. She wears a tight orange-red leotard cut high "
        "at the hips and thigh-high red stockings banded in gold, like a bunny girl's costume. Her face is smooth "
        "and black, a green gem at her throat, under a gold headdress with two pale rabbit-ear plumes, magenta "
        "strands streaming behind. Cream ribbons curl around her, and she looks straight ahead."},
};
const Use kPersonas[] = {
  {0, "Ps1001_010"}, {1, "Ps1001_020"}, {2, "Ps1002_020"}, {3, "Ps1001_030"}, {4, "Ps1002_030"}, {5, "Ps1001_040"},
  {6, "Ps1002_040"}, {7, "Ps1001_050"}, {8, "Ps1002_050"}, {9, "Ps1001_060"}, {10, "Ps1002_060"}, {11, "Ps1001_070"},
  {12, "Ps1002_070"}, {13, "Ps1001_080"}, {14, "Ps1002_080"}, {15, "Ps1001_100"}, {16, "Ps1001_090"},
  {17, "Ps1001_110"}, {35, "Ps0001_000"}, {36, "Ps0001_010"}, {37, "Ps0001_020"}, {38, "Ps0001_030"},
  {39, "Ps0001_040"}, {40, "Ps0001_050"}, {41, "Ps0001_060"}, {42, "Ps0001_070"}, {43, "Ps0001_080"},
  {44, "Ps0001_090"}, {45, "Ps0001_100"}, {46, "Ps0001_110"}, {47, "Ps0001_120"}, {48, "Ps0002_000"},
  {49, "Ps0002_010"}, {50, "Ps0003_000"}, {51, "Ps0003_010"}, {52, "Ps0003_020"}, {53, "Ps0003_030"},
  {54, "Ps0003_040"}, {55, "Ps0004_000"}, {56, "Ps0004_010"}, {57, "Ps0005_000"}, {58, "Ps0005_010"},
  {59, "Ps0005_020"}, {60, "Ps0005_030"}, {61, "Ps0005_040"}, {62, "Ps0005_050"}, {63, "Ps0005_060"},
  {64, "Ps1001_010"}, {65, "Ps1001_011"}, {66, "Ps0005_070"}, {67, "Ps0005_080"}, {68, "Ps0011_000"},
  {69, "Ps0011_010"}, {70, "Ps0011_020"}, {71, "Ps0011_030"}, {72, "Ps0011_040"}, {73, "Ps0011_050"},
  {74, "Ps0012_000"}, {75, "Ps0012_010"}, {76, "Ps0012_020"}, {77, "Ps0012_030"}, {78, "Ps0012_040"},
  {79, "Ps0012_050"}, {80, "Ps0013_000"}, {81, "Ps0013_010"}, {82, "Ps0013_020"}, {83, "Ps0013_030"},
  {84, "Ps0013_040"}, {85, "Ps0013_050"}, {86, "Ps0013_060"}, {87, "Ps0014_000"}, {88, "Ps0014_010"},
  {89, "Ps0015_000"}, {90, "Ps0015_010"}, {91, "Ps0021_000"}, {92, "Ps0021_010"}, {93, "Ps0021_020"},
  {94, "Ps0021_030"}, {95, "Ps0021_040"}, {96, "Ps0021_050"}, {97, "Ps0021_060"}, {98, "Ps0021_070"},
  {99, "Ps0021_080"}, {100, "Ps0021_090"}, {101, "Ps0022_000"}, {102, "Ps0022_010"}, {103, "Ps0022_020"},
  {104, "Ps0022_030"}, {105, "Ps0022_040"}, {106, "Ps0022_050"}, {107, "Ps0022_060"}, {108, "Ps0022_070"},
  {109, "Ps0022_080"}, {110, "Ps0022_090"}, {111, "Ps0022_100"}, {112, "Ps0023_000"}, {113, "Ps0023_010"},
  {114, "Ps0023_020"}, {115, "Ps0023_030"}, {116, "Ps0023_040"}, {117, "Ps0023_050"}, {118, "Ps0024_000"},
  {119, "Ps0024_010"}, {120, "Ps0024_020"}, {121, "Ps0024_030"}, {122, "Ps0025_000"}, {123, "Ps0025_010"},
  {124, "Ps0031_000"}, {125, "Ps0031_010"}, {126, "Ps0031_020"}, {127, "Ps0031_030"}, {128, "Ps1005_010"},
  {129, "Ps0031_040"}, {130, "Ps0032_000"}, {131, "Ps0034_000"}, {132, "Ps0034_010"}, {133, "Ps0034_020"},
  {134, "Ps0035_000"}, {135, "Ps0035_010"}, {136, "Ps0035_020"}, {137, "Ps0035_030"}, {138, "Ps0041_000"},
  {139, "Ps0041_010"}, {140, "Ps0041_020"}, {141, "Ps0042_000"}, {142, "Ps0042_010"}, {143, "Ps0044_000"},
  {144, "Ps0044_010"}, {145, "Ps0044_020"}, {146, "Ps0045_000"}, {147, "Ps0051_000"}, {148, "Ps0051_010"},
  {149, "Ps0051_020"}, {150, "Ps0051_030"}, {151, "Ps0051_040"}, {152, "Ps0051_050"}, {153, "Ps0051_060"},
  {154, "Ps0051_070"}, {155, "Ps0051_080"}, {156, "Ps0052_000"}, {157, "Ps0052_010"}, {158, "Ps0052_020"},
  {159, "Ps0052_030"}, {160, "Ps0053_000"}, {161, "Ps0053_010"}, {162, "Ps0053_020"}, {163, "Ps0053_030"},
  {164, "Ps0053_040"}, {165, "Ps0054_000"}, {166, "Ps0054_010"}, {167, "Ps0054_020"}, {168, "Ps0054_030"},
  {169, "Ps0054_040"}, {170, "Ps0054_050"}, {171, "Ps0055_000"}, {172, "Ps0055_010"}, {173, "Ps0055_020"},
  {174, "Ps0061_000"}, {175, "Ps0061_010"}, {176, "Ps0061_020"}, {177, "Ps0061_030"}, {178, "Ps0061_040"},
  {179, "Ps0062_000"}, {180, "Ps0062_010"}, {181, "Ps0062_020"}, {182, "Ps0062_030"}, {183, "Ps1002_010"},
  {184, "Ps0064_000"}, {185, "Ps0064_010"}, {186, "Ps0065_000"}, {187, "Ps0065_010"}, {188, "Ps0065_020"},
  {189, "Ps0071_000"}, {190, "Ps0071_010"}, {191, "Ps0071_020"}, {192, "Ps0072_000"}, {194, "Ps0072_010"},
  {195, "Ps0081_000"}, {196, "Ps0081_010"}, {197, "Ps0081_020"}, {198, "Ps0081_030"}, {199, "Ps0081_040"},
  {200, "Ps0081_050"}, {201, "Ps0082_000"}, {202, "Ps0082_010"}, {203, "Ps0082_020"}, {204, "Ps0083_000"},
  {205, "Ps0083_010"}, {206, "Ps0084_000"}, {207, "Ps0085_000"}, {208, "Ps0085_010"}, {221, "Ps2001_020"},
  {222, "Ps2001_030"}, {223, "Ps2001_010"}, {232, "Ps0023_050"}, {233, "Ps0022_070"}, {234, "Ps0035_010"},
  {235, "Ps0013_010"}, {236, "Ps0064_000"}, {237, "Ps0001_110"}, {238, "Ps0044_020"}, {239, "Ps0061_020"},
  {240, "Ps0052_000"}, {241, "Ps1002_020"}, {242, "Ps1002_030"}, {243, "Ps1002_040"}, {244, "Ps1002_050"},
  {245, "Ps1002_070"}, {246, "Ps1002_080"}, {247, "Ps1001_090"}, {248, "Ps0021_040"}, {249, "Ps0011_030"},
  {250, "Ps0005_010"}, {251, "Ps0023_030"}, {252, "Ps0031_010"}, {253, "Ps5001_010"}, {254, "Ps0061_010"},
  {255, "Ps5002_010"}, {256, "Ps0085_010"}, {300, "Ps5001_010"}, {301, "Ps5001_020"}, {302, "Ps5001_030"},
  {303, "Ps5001_040"}, {304, "Ps5001_050"}, {305, "Ps5001_060"}, {306, "Ps5001_070"}, {307, "Ps5001_080"},
  {308, "Ps5001_090"}, {309, "Ps5002_010"}, {310, "Ps5002_020"}, {311, "Ps5002_030"}, {312, "Ps5002_040"},
  {313, "Ps5002_050"}, {314, "Ps5002_060"}, {315, "Ps5002_070"}, {316, "Ps5002_080"}, {317, "Ps5002_090"},
  {318, "Ps5003_010"}, {319, "Ps5003_020"}, {320, "Ps5003_030"},
};
const Use kEnemies[] = {
  {1, "Em0011_000"}, {2, "Em0011_001"}, {3, "Em0011_002"}, {4, "Em0011_003"}, {5, "Em0012_000"}, {6, "Em0012_001"},
  {7, "Em0012_002"}, {8, "Em0012_003"}, {9, "Em0013_000"}, {10, "Em0013_001"}, {11, "Em0013_002"},
  {12, "Em0013_003"}, {13, "Em0001_000"}, {18, "Em0021_000"}, {19, "Em0021_001"}, {20, "Em0021_002"},
  {21, "Em0021_003"}, {22, "Em0022_000"}, {23, "Em0022_001"}, {24, "Em0022_002"}, {25, "Em0022_003"},
  {26, "Em0023_000"}, {27, "Em0023_001"}, {28, "Em0023_002"}, {29, "Em0023_003"}, {30, "Em0001_001"},
  {35, "Em0031_000"}, {36, "Em0031_001"}, {37, "Em0031_002"}, {38, "Em0031_003"}, {39, "Em0032_000"},
  {40, "Em0032_001"}, {41, "Em0032_002"}, {42, "Em0032_003"}, {43, "Em0033_000"}, {44, "Em0033_001"},
  {45, "Em0033_002"}, {46, "Em0033_003"}, {47, "Em0001_002"}, {52, "Em0041_000"}, {53, "Em0041_001"},
  {54, "Em0041_002"}, {55, "Em0041_003"}, {56, "Em0042_000"}, {57, "Em0042_001"}, {58, "Em0042_002"},
  {59, "Em0042_003"}, {60, "Em0043_000"}, {61, "Em0043_001"}, {62, "Em0043_002"}, {63, "Em0043_003"},
  {64, "Em0001_003"}, {69, "Em0051_000"}, {70, "Em0051_001"}, {71, "Em0051_002"}, {72, "Em0051_003"},
  {73, "Em0052_000"}, {74, "Em0052_001"}, {75, "Em0052_002"}, {76, "Em0052_003"}, {77, "Em0053_000"},
  {78, "Em0053_001"}, {79, "Em0053_002"}, {80, "Em0053_003"}, {81, "Em0001_004"}, {84, "Em0084_000"},
  {86, "Em0061_000"}, {87, "Em0061_001"}, {88, "Em0061_002"}, {89, "Em0061_003"}, {90, "Em0062_000"},
  {91, "Em0062_001"}, {92, "Em0062_002"}, {93, "Em0062_003"}, {94, "Em0063_000"}, {95, "Em0063_001"},
  {96, "Em0063_002"}, {97, "Em0063_003"}, {98, "Em0001_005"}, {103, "Em0071_000"}, {104, "Em0071_001"},
  {105, "Em0071_002"}, {106, "Em0071_003"}, {107, "Em0072_000"}, {108, "Em0072_001"}, {109, "Em0072_002"},
  {110, "Em0072_003"}, {111, "Em0073_000"}, {112, "Em0073_001"}, {113, "Em0073_002"}, {114, "Em0073_003"},
  {115, "Em0001_006"}, {120, "Em0111_000"}, {121, "Em0111_001"}, {122, "Em0111_002"}, {123, "Em0111_003"},
  {124, "Em0112_000"}, {125, "Em0112_001"}, {126, "Em0112_002"}, {127, "Em0112_003"}, {128, "Em0113_000"},
  {129, "Em0113_001"}, {130, "Em0113_002"}, {131, "Em0113_003"}, {132, "Em0001_010"}, {137, "Em0091_000"},
  {138, "Em0091_001"}, {139, "Em0091_002"}, {140, "Em0091_003"}, {141, "Em0092_000"}, {142, "Em0092_001"},
  {143, "Em0092_002"}, {144, "Em0092_003"}, {145, "Em0093_000"}, {146, "Em0093_001"}, {147, "Em0093_002"},
  {148, "Em0093_003"}, {149, "Em0001_008"}, {154, "Em0101_000"}, {155, "Em0101_001"}, {156, "Em0102_000"},
  {157, "Em0102_001"}, {158, "Em0103_000"}, {159, "Em0103_001"}, {160, "Em0104_000"}, {161, "Em0104_001"},
  {162, "Em0105_000"}, {163, "Em0105_001"}, {164, "Em0105_002"}, {165, "Em0105_003"}, {166, "Em0001_009"},
  {171, "Em0081_000"}, {172, "Em0081_001"}, {173, "Em0081_002"}, {174, "Em0081_003"}, {175, "Em0082_002"},
  {176, "Em0082_000"}, {177, "Em0082_001"}, {178, "Em0082_003"}, {179, "Em0083_000"}, {180, "Em0083_001"},
  {181, "Em0083_002"}, {182, "Em0083_003"}, {183, "Em0001_007"}, {188, "Em0121_000"}, {189, "Em0121_001"},
  {190, "Em0121_002"}, {191, "Em0121_003"}, {192, "Em0122_000"}, {193, "Em0122_001"}, {194, "Em0122_002"},
  {195, "Em0122_003"}, {196, "Em0123_000"}, {197, "Em0123_001"}, {198, "Em0123_002"}, {199, "Em0123_003"},
  {200, "Em0001_011"}, {205, "Em0011_004"}, {206, "Em0011_004"}, {207, "Em0011_004"}, {208, "Em0011_004"},
  {209, "Em0011_004"}, {210, "Em0011_004"}, {211, "Em0011_004"}, {212, "Em0011_004"}, {213, "Em0011_004"},
  {214, "Em0011_004"}, {215, "Em0011_004"}, {220, "Em0131_000"}, {221, "Em0001_000"}, {222, "Em0091_002"},
  {223, "Em0071_000"}, {224, "Em0011_000"}, {225, "Em0072_000"}, {226, "Em0082_000"}, {227, "Em0083_001"},
  {228, "Em0091_001"}, {229, "Em0031_000"}, {230, "Em0032_003"}, {231, "Em0052_001"}, {232, "Em0061_001"},
  {233, "Em0042_003"}, {234, "Em0062_000"}, {235, "Em0071_000"}, {236, "Em0022_000"}, {237, "Em0011_001"},
  {238, "Em0112_000"}, {239, "Em0012_000"}, {240, "Em0001_000"}, {241, "Em0021_000"}, {242, "Em0001_001"},
  {243, "Em0013_000"}, {244, "Em0012_001"}, {245, "Em0033_002"}, {246, "Em0082_001"}, {247, "Em0072_000"},
  {248, "Em0122_000"}, {249, "Em0101_001"}, {250, "Em0051_001"}, {251, "Em0043_003"}, {252, "Em0121_000"},
  {253, "Em0022_000"}, {254, "Em0093_002"}, {255, "Em0112_000"}, {256, "Em0112_001"}, {257, "Em0105_001"},
  {258, "Em0063_003"}, {259, "Em0063_000"}, {260, "Em0013_001"}, {261, "Em0011_001"}, {262, "Em0023_000"},
  {263, "Em0021_003"}, {264, "Em0052_003"}, {265, "Em0042_001"}, {266, "Em0033_000"}, {267, "Em0001_000"},
  {268, "Em0032_002"}, {269, "Em0105_002"}, {270, "Em0073_000"}, {271, "Em0033_001"}, {272, "Em0012_003"},
  {273, "Em0122_001"}, {274, "Em0011_002"}, {275, "Em0011_003"}, {276, "Em0043_001"}, {277, "Em0081_000"},
  {278, "Em0113_000"}, {279, "Em0052_002"}, {280, "Em0022_001"}, {281, "Em0071_003"}, {282, "Em0042_002"},
  {283, "Em0111_000"}, {284, "Em0062_001"}, {285, "Em0082_003"}, {286, "Em0073_001"}, {287, "Em0023_002"},
  {288, "Em0053_002"}, {289, "Em0113_001"}, {290, "Em0111_002"}, {291, "Em0073_003"}, {292, "Em0093_000"},
  {293, "Em0092_003"}, {294, "Em0103_001"}, {295, "Em0122_001"}, {296, "Em0001_000"}, {297, "Em0021_000"},
  {300, "Em0061_000"}, {301, "Em0001_000"}, {302, "Em0013_000"}, {303, "Em0073_000"}, {304, "Em0061_000"},
  {305, "Em0013_000"}, {306, "Em0021_003"}, {307, "Em0043_000"}, {308, "Em0043_003"}, {309, "Em0072_003"},
  {310, "Em0101_000"}, {311, "Em0021_000"}, {312, "Em0101_001"}, {313, "Em0022_002"}, {314, "Em0102_001"},
  {315, "Em0021_000"}, {316, "Em0022_002"}, {317, "Em0062_001"}, {318, "Em0052_001"}, {319, "Em0063_003"},
  {320, "Em0023_003"}, {321, "Em0121_002"}, {322, "Em0011_004"}, {323, "Em0011_003"}, {324, "Em0011_002"},
  {325, "Em0011_001"}, {326, "Em0011_000"}, {327, "Em0033_003"}, {328, "Em0083_002"}, {329, "Em0022_003"},
  {330, "Em0092_001"}, {331, "Em0042_003"}, {332, "Em0032_003"}, {333, "Em0062_003"}, {334, "Em0001_011"},
  {335, "Em0082_003"}, {336, "Em0112_002"}, {337, "Em0112_000"}, {338, "Em0112_001"}, {339, "Em0112_003"},
  {340, "Em0073_003"}, {341, "Em0081_003"}, {342, "Em0081_002"}, {343, "Em0081_001"}, {344, "Em0081_000"},
  {345, "Em0084_000"}, {348, "Em0001_005"}, {349, "Em0001_000"}, {350, "Human_Takaya"}, {351, "Human_Jin"},
  {352, "Human_Chidori"}, {353, "Human_Jin"}, {354, "Human_Takaya"}, {355, "Em0084_000"}, {356, "Human_Takaya"},
  {357, "Human_Astrea357"}, {358, "Human_Astrea358"}, {359, "Human_Astrea359"}, {360, "Human_Astrea360"}, {361, "Human_Astrea361"},
  {362, "Human_Astrea362"}, {363, "Human_Astrea363"}, {364, "Em0601_000"}, {369, "Em0021_000"}, {370, "Em0511_000"},
  {371, "Em0021_000"}, {372, "Em0021_000"}, {373, "Em0521_000"}, {376, "Em0522_000"}, {380, "Em0531_000"},
  {381, "Em0532_000"}, {382, "Em0541_000"}, {383, "Em0542_000"}, {384, "Em0543_000"}, {385, "Em0551_000"},
  {386, "Em0561_000"}, {387, "Em0562_000"}, {388, "Em0571_000"}, {389, "Em0572_000"}, {390, "Em0572_000"},
  {391, "Em0572_000"}, {392, "Em0572_000"}, {393, "Em0572_000"}, {394, "Em0572_000"}, {395, "Em0572_000"},
  {396, "Em0581_000"}, {397, "Em0581_000"}, {398, "Em0581_000"}, {399, "Em0581_000"}, {400, "Em0581_000"},
  {401, "Em0581_000"}, {402, "Em0581_000"}, {403, "Em0581_000"}, {404, "Em0581_000"}, {405, "Em0581_000"},
  {406, "Em0581_000"}, {407, "Em0581_000"}, {408, "Em0581_000"}, {409, "Em0581_000_Death"},
  {410, "Em0582_000"}, {412, "Em0601_000"}, {413, "Em0601_000"}, {414, "Em0601_000"},
  {415, "Em0601_000"}, {416, "Em0601_000"}, {430, "Em0083_003"}, {431, "Em0061_003"}, {432, "Em0081_002"},
  {433, "Em0081_001"}, {434, "Em0081_000"}, {435, "Em0104_001"}, {436, "Em0121_003"}, {437, "Em0082_002"},
  {438, "Em0122_002"}, {439, "Em0105_003"}, {440, "Em0043_003"}, {441, "Em0021_002"}, {442, "Em0011_003"},
  {443, "Em0112_002"}, {444, "Em0093_003"}, {445, "Em0062_003"}, {446, "Em0113_003"}, {447, "Em0053_003"},
  {448, "Em0123_003"}, {449, "Em0122_003"}, {450, "Em0033_003"}, {451, "Em0081_003"}, {452, "Em0011_004"},
  {453, "Em0011_004"}, {454, "Em0011_004"}, {455, "Em0011_004"}, {456, "Em0011_004"}, {457, "Em0011_004"},
  {458, "Em0011_004"}, {459, "Em0011_004"}, {460, "Em0011_004"}, {461, "Em0011_004"}, {462, "Em0062_004"},
  {463, "Em0082_004"}, {464, "Em0001_007"}, {465, "Em0123_004"}, {466, "Em0041_004"}, {467, "Em0083_004"},
  {468, "Em0063_004"}, {469, "Em0032_004"}, {470, "Em0073_004"}, {471, "Em0023_004"}, {472, "Em0121_004"},
  {473, "Em0092_004"}, {474, "Em0113_004"}, {475, "Em0073_005"}, {476, "Em0052_004"}, {477, "Em0123_005"},
  {478, "Em0051_001"}, {479, "Em0053_001"}, {480, "Em0042_000"}, {481, "Em0113_002"}, {482, "Em0063_003"},
  {483, "Em0104_001"}, {484, "Em0105_003"}, {485, "Em0001_004"}, {500, "Human_Elizabeth"}, {501, "Human_Elizabeth"},
  {502, "Human_Elizabeth"}, {503, "Human_Elizabeth"}, {504, "Human_Elizabeth"}, {505, "Human_Elizabeth"},
  {506, "Human_Elizabeth"}, {507, "Human_Elizabeth"}, {508, "Human_Elizabeth"}, {509, "Human_Elizabeth"},
  {510, "Human_Astrea510"}, {511, "Human_Astrea510"}, {512, "Human_Astrea510"}, {513, "Human_Astrea510"},
  {514, "Human_Astrea510"}, {515, "Human_Astrea510"}, {516, "Human_Astrea510"}, {517, "Human_Astrea510"},
  {520, "Em0023_000"}, {521, "Em0105_000"}, {522, "Em0103_000"}, {523, "Em0033_000"}, {524, "Em0092_000"},
  {525, "Em0053_001"}, {526, "Em0083_003"}, {527, "Em0031_003"}, {528, "Em0123_003"}, {529, "Em0111_002"},
  {530, "Em0121_001"}, {531, "Em0013_003"}, {532, "Em0051_003"}, {533, "Em0041_003"}, {534, "Em0043_002"},
  {535, "Em0112_002"}, {536, "Em0105_003"}, {537, "Em0113_003"}, {538, "Em0072_003"}, {539, "Em0023_003"},
  {540, "Em0092_003"}, {541, "Em0052_003"}, {542, "Em0104_001"}, {543, "Em0042_003"}, {570, "Human_Astrea570"},
  {571, "Human_Astrea570"}, {572, "Human_Astrea570"}, {573, "Human_Astrea570"}, {574, "Human_Astrea570"},
  {575, "Human_Astrea570"}, {576, "Human_Astrea570"}, {577, "Human_Astrea570"}, {578, "Human_Astrea570"},
  {579, "Human_Astrea570"}, {590, "Human_Astrea570"}, {591, "Human_Astrea570"}, {592, "Human_Astrea570"},
  {593, "Human_Astrea570"}, {594, "Human_Astrea570"}, {595, "Human_Astrea570"}, {596, "Human_Astrea570"},
  {597, "Human_Astrea570"}, {598, "Human_Astrea570"}, {599, "Human_Astrea570"},
};
