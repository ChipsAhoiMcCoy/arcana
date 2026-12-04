# NVDA controller interface

`nvdaController.idl` and `nvdaController.acf` are copied unchanged from Prism (https://github.com/ethindp/prism,
`idl/`), which received permission to license these NVDA controller client definitions, and what is generated from
them, under MPL-2.0 (see Prism's NOTICE in `../prism-bin/prism-sdk-v0.18.1`). They describe NVDA's own RPC interface
(https://github.com/nvaccess/nvda). The build runs MIDL on them for the mod's client stub (`src/nvda_follow.cpp`):
the mod uses `speakSsml` called synchronously, which returns once NVDA has finished saying a line.
