# sound/ - stock-shaped view of the B3313 audio data

This tree is **generated** by `tools/sound_tree.py` from `out/audio/`
(`make tree`). It mirrors the layout of the upstream n64decomp/sm64 `sound/`
directory so the decomp reads like a stock decomp.

It is **presentation only**. The byte-exact rebuild path is:

    out/audio/  --(tools/bank_build.py)-->  rom/blobs/audio_*.bin

and it never reads this directory. Editing files here does not change the
rebuilt ROM.

## Divergences from stock sm64

| stock sm64 | B3313 v1.0.2 |
|---|---|
| 139 sequences, ids 0-138 | 125 sequence slots, ids 0-124, several unused |
| named banks (`00_overworld`, `12_cheer`) | banks are unnamed; dir/JSON name is the 2-digit index |
| each bank owns its own TBL sample region | all 38 TBL entries alias **one** shared 2,336,208-byte sample region |
| samples named `NN_instrument` | samples named by byte offset in the shared region (`<off>_<bank>.aiff`) |
| instruments named by preset (`grand_piano`) | instruments named by slot index (`00`..`1a`) |
| `sequences.json` maps id -> bank names | same, using the 2-digit bank indices |
| envelopes end with `stop` | some B3313 envelopes end with `hang` or an explicit end op instead |

`sound/sound_banks/NN.json` keeps a `samples` table (offset/size/loop) that
stock does not have, because with one shared region the offset is the only
stable sample identity.
