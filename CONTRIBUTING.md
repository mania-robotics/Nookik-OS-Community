# Contributing

Start with a small issue describing the intended behavior. Use a topic branch and add a focused regression test. Run sh tools/check.sh and include the result. For board changes provide the exact model and distinguish simulation from device testing.

Keep portable logic in core and hardware details in ports or MiniFace. See [the porting guide](docs/PORTING.md) and [language format](docs/LANGUAGE_PACKS.md). Keep services optional. Contributions to MPL files use MPL 2.0. Document new sources and permissions.

Never attach device images, keys, private recordings, account details or raw pairing logs. Follow [security guidance](SECURITY.md).

## Inventory

Stage new paths before generating the source inventory. Run `python3 tools/inventory.py`, stage docs/sbom.cdx.json and run `python3 tools/inventory.py --check`. The generator reads tracked paths and current working-tree bytes. Use a clean checkout for verification. Review any new third-party materials in [the register](docs/COMPLIANCE.md).
