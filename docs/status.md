# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 25196 of 40723 (61.9%) | 4021 KB of 7279 KB (55.2%) | 3447 KB of 3595 KB (95.9%) | 234 of 758 |
| Sniper Elite V2 (`game`) | 7849 of 16761 (46.8%) | 1222 KB of 3005 KB (40.7%) | 56 KB of 112 KB (50.5%) | 99 of 433 |
| Axon (`axon`) | 2484 of 3382 (73.4%) | 406 KB of 583 KB (69.7%) | 11 KB of 15 KB (72.0%) | 66 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **35605 of 60942 (58.4%)** | **5699 KB of 10916 KB (52.2%)** | **3524 KB of 3731 KB (94.4%)** | **408 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
