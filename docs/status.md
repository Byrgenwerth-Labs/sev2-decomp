# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 29454 of 40723 (72.3%) | 4756 KB of 7279 KB (65.3%) | 3560 KB of 3595 KB (99.0%) | 250 of 758 |
| Sniper Elite V2 (`game`) | 10464 of 16761 (62.4%) | 1639 KB of 3005 KB (54.5%) | 80 KB of 112 KB (71.6%) | 114 of 433 |
| Axon (`axon`) | 2490 of 3382 (73.6%) | 410 KB of 583 KB (70.3%) | 13 KB of 15 KB (87.5%) | 93 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **42484 of 60942 (69.7%)** | **6854 KB of 10916 KB (62.8%)** | **3662 KB of 3731 KB (98.2%)** | **466 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
