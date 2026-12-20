# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 21269 of 40723 (52.2%) | 3457 KB of 7279 KB (47.5%) | 3436 KB of 3595 KB (95.6%) | 212 of 758 |
| Sniper Elite V2 (`game`) | 3768 of 16761 (22.5%) | 591 KB of 3005 KB (19.7%) | 19 KB of 112 KB (16.8%) | 85 of 433 |
| Axon (`axon`) | 1564 of 3382 (46.2%) | 248 KB of 583 KB (42.5%) | 5 KB of 15 KB (36.8%) | 40 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **26677 of 60942 (43.8%)** | **4345 KB of 10916 KB (39.8%)** | **3471 KB of 3731 KB (93.0%)** | **346 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
