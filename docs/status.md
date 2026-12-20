# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 20573 of 40723 (50.5%) | 3346 KB of 7279 KB (46.0%) | 3434 KB of 3595 KB (95.5%) | 213 of 758 |
| Sniper Elite V2 (`game`) | 2286 of 16761 (13.6%) | 328 KB of 3005 KB (10.9%) | 11 KB of 112 KB (10.1%) | 83 of 433 |
| Axon (`axon`) | 1315 of 3382 (38.9%) | 198 KB of 583 KB (33.9%) | 3 KB of 15 KB (23.7%) | 38 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **24250 of 60942 (39.8%)** | **3921 KB of 10916 KB (35.9%)** | **3459 KB of 3731 KB (92.7%)** | **343 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
