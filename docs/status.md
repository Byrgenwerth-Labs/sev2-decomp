# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 25063 of 40723 (61.5%) | 3989 KB of 7279 KB (54.8%) | 3445 KB of 3595 KB (95.8%) | 233 of 758 |
| Sniper Elite V2 (`game`) | 7539 of 16761 (45.0%) | 1176 KB of 3005 KB (39.1%) | 46 KB of 112 KB (41.4%) | 99 of 433 |
| Axon (`axon`) | 2427 of 3382 (71.8%) | 398 KB of 583 KB (68.3%) | 10 KB of 15 KB (71.2%) | 65 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **35105 of 60942 (57.6%)** | **5613 KB of 10916 KB (51.4%)** | **3511 KB of 3731 KB (94.1%)** | **406 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
