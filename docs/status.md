# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 37978 of 40723 (93.3%) | 6257 KB of 7279 KB (86.0%) | 3585 KB of 3595 KB (99.7%) | 339 of 758 |
| Sniper Elite V2 (`game`) | 14864 of 16761 (88.7%) | 2648 KB of 3005 KB (88.1%) | 95 KB of 112 KB (85.4%) | 129 of 433 |
| Axon (`axon`) | 3006 of 3382 (88.9%) | 490 KB of 583 KB (84.1%) | 14 KB of 15 KB (92.8%) | 107 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **55924 of 60942 (91.8%)** | **9444 KB of 10916 KB (86.5%)** | **3704 KB of 3731 KB (99.3%)** | **584 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
