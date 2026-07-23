# Project Structure

## Organization Philosophy

小規模プロジェクトとして、仕様書と実装を分けて管理する。実装コードは機能をまたぐよりも責務単位で分離し、ゲームルールと UI 的な入出力処理の境界を明確にする。

## Directory Patterns

### Specification Assets
**Location**: `/.kiro/specs/`  
**Purpose**: 機能ごとの requirements、design、tasks、research などの仕様成果物を配置する  
**Example**: `/.kiro/specs/〇×ゲーム/requirements.md`

### Steering Documents
**Location**: `/.kiro/steering/`  
**Purpose**: プロジェクト全体で共有する方針、技術判断、構成ルールを配置する  
**Example**: `/.kiro/steering/tech.md`

### Source Code
**Location**: `/src/`  
**Purpose**: ゲームロジック、状態管理、入出力処理などの実装コードを配置する  
**Example**: `/src/game.cpp`

### Tests
**Location**: `/tests/`  
**Purpose**: ルール判定や状態遷移の検証コードを配置する  
**Example**: `/tests/game_rules_test.cpp`

## Naming Conventions

- **Files**: `snake_case` または既存ビルド設定に従う一貫した命名
- **Components**: クラス名は `PascalCase`
- **Functions**: 関数名は `camelCase` または既存規約に合わせて統一

## Import Organization

```cpp
#include "game_board.h"
#include "game_rules.h"
#include <array>
#include <iostream>
```

**Path Aliases**:
- なし。初期段階では相対または通常の include 解決を使う

## Code Organization Principles

ゲーム状態の更新規則は純粋なロジックとして切り出し、標準入力や標準出力への依存を直接持たせない。入出力層は状態表示とプレイヤー入力の受け渡しに専念させる。

---
_Document patterns, not file trees. New files following patterns shouldn't require updates_
