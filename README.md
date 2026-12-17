<h1 align="center">PickPkt</h1>

> [!WARNING]
> **Fair warning:** This project is for learning purposes only — use it at your own risk.
> The authors are not liable for any disciplinary actions against you.
> Cheating is an art. Don't blame us for your incompetence if you get caught ;)

PickPkt —*read as "pick packet"*— is an object-oriented solution to streamlining _code-borrowing_ in Computer Science labs. It watches a folder for changes, shares diffs with peers over the network,
and tracks matching/mismatched edits across devices.


## Key Features

- **Peer-to-Peer Connection** — find and link up with classmates on the network
- **Live Change Detection** — edits to your folder are picked up the moment you save
- **Diff-Based Syncing** — only changed lines are sent, keeping everyone in sync
- **Chunk/Raw Code Borrowing** — sync changes automatically as chunks, or browse and copy the code you need by hand

## How to Use

To use this, you need to have Linux with: `g++`, `make`, `libX11`.
Clone the repo, compile the code as:

```sh
make          # debug build
make release  # optimized build
```

The binary should be present at `bin/pickpkt` (or `bin/release/pickpkt` for the release build).

## Team

- Hashir Irfan — Core Sync Engine
- Abdur Rehman Imran — Peer-to-Peer Network
- Saim Raza — User Interface
- Hamza Shahid — User Interface
