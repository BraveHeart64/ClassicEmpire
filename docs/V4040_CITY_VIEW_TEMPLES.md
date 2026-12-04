# v4.0.40 — Religious buildings restored to View City

The city panorama previously iterated the single generic Temple building bit, so multiple constructed sanctuaries were represented by at most one generic building.

The panorama now iterates `City::sanctuaries` and renders a separate architectural miniature for each completed faith using `drawTempleCardIcon`, with the religion-specific building name. The generic Temple slot is skipped to prevent duplication. Other completed buildings continue to display as before.

Open a city and press V to view the panorama. Test with two or more different temples in the same city; selling or demolishing one should remove only that temple from the panorama.

The source archive was integrity-checked; a full SDL3 build and gameplay test were not performed.
