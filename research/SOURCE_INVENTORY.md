# Source inventory — 2026-12-06

| Evidence | Location / status |
|---|---|
| Legacy stages 00–21 | Original root directories preserved |
| Variant II stages 11–14 | `variant-II/`, merged PR #13; 227 files preserved |
| Organized workspace and Paper I | `ueec_v2/`, exact source tree from research/paper-01 |
| Papers II–III | Published dataset DOI 10.5281/zenodo.24872519; original dataset preserved in [Dataset](../ueec_v2/Research/Papers_02_03/Dataset/) |
| Paper IV | Published dataset DOI 10.5281/zenodo.24897138; original dataset preserved in [Dataset](../ueec_v2/Research/Paper_04/Dataset/) |
| Paper V | [Published dataset](https://doi.org/10.5281/zenodo.24941808); [dataset mirror](../ueec_v2/Research/Paper_05/Dataset/); [local experimental archives](../ueec_v2/Research/Paper_05/README.md); final matrix and regression reported PASS on 2026-12-07 |

## Local archive integrity observations

ZIP CRC and available internal SHA-256 manifests were checked in the research workspace. These are not new executable test results and do not establish equivalence with the current repository. Identical copies of the 11.10.5 execution-model archive were detected. Failed/superseded fixes should be kept as historical evidence, not selected as canonical source.

| Archive | SHA-256 |
|---|---|
| Paper02_11.10.5_Execution_Models.zip | ffb487ef4d5805b2f8f6f4bd083dcd354f11a030b357bbcd9b58fb68b4a1b7f6 |
| Paper02_11.10.6_Execution_Scalability.zip | f692ce462aedbf7a93ad51a30cca16d2e0003e13e2b7d8ffdaff311b95447a24 |
| Paper02_11.10.7_Execution_Isolation.zip | c84c5d8e88cb00c797798496a91a3b638b1e4cc18d25e6cacf1825642c35cdea |
| UEEC_Papers_II_III_Experimental_Data_Licensed.zip | 765c5f4f490f5d4fea8c9fe7ad7e38e11663ce8f6e582583ad4202c8efe4410d |
| UEEC_13_10_Integration.zip | 34ee88ac51aff61de1c4fc6b93d2515b77a7afc3018b41c388c899a3be6c8fd9 |
| UEEC_Paper_IV_Dataset_v1.0.zip | 760e5563f474976188d6941346d3b0d632659542268c724f85492e926490e3d8 |
| UEEC_13_11_8_Final.zip | 07a87b44ad1c67eeeef91ff6435793d1b82f9c3074b283aa8dac994c594260fc |

Do not confuse published datasets, source snapshots, and in-progress experimental artifacts. Do not merge distinct loading models or replace stage-local headers without a format/ABI audit. The two published dataset ZIPs were imported byte-for-byte in commit `086e323076e6a2645d8ee42772357e42f3b3da44` using the author's local Git client. ZIP CRC and SHA-256 were checked locally before push. Nested source snapshots are preserved in the archives, not yet expanded or integrated into the reference implementation. Other individual archives in the table are historical inventory, not independently uploaded by this change.

Paper V's local publication package was imported by the author at `0926149d9c99108a51d6c9a7e3fde6473962c2e8`, following successful local ZIP CRC and SHA-256 checks. SHA-256: `4865d4b72072c1c4981cb8574d927ba42bdbeb3647360e3560e1e712b5340e93`. Independent download from Zenodo was not verified.
