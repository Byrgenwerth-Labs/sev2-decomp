# Status

![Progress map](status.svg)

| Category | Functions | Code | Data | Complete units |
|---|---:|---:|---:|---:|
| Asura engine (`asura`) | 21535 of 40723 (52.9%) | 3500 KB of 7279 KB (48.1%) | 3437 KB of 3595 KB (95.6%) | 218 of 758 |
| Sniper Elite V2 (`game`) | 4654 of 16761 (27.8%) | 741 KB of 3005 KB (24.6%) | 22 KB of 112 KB (20.0%) | 92 of 433 |
| Axon (`axon`) | 1977 of 3382 (58.5%) | 321 KB of 583 KB (55.1%) | 8 KB of 15 KB (52.7%) | 54 of 168 |
| Middleware (`middleware`) | 76 of 76 (100.0%) | 49 KB of 49 KB (100.0%) | 10 KB of 10 KB (100.0%) | 9 of 9 |
| **Total** | **28242 of 60942 (46.3%)** | **4611 KB of 10916 KB (42.2%)** | **3477 KB of 3731 KB (93.2%)** | **373 of 1368** |

Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global counts only when the gate splices its bytes and referents identically into a copy of `SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or `// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress (compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch or annotation error.
