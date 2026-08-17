# 〇×ゲームで学ぶC++コード解説

この文書は、このリポジトリにある実装を題材にC++を学ぶためのガイドです。一般的な説明と、このプロジェクト固有の実装を分けて扱います。コード例は説明に必要な短い部分だけを引用します。

対象の主なファイルは、[`src/`](../src/)、[`tests/`](../tests/)、[`CMakeLists.txt`](../CMakeLists.txt)です。

## 1. このプロジェクトで学べるC++要素

| テーマ | 実例 | このプロジェクトでの用途 |
|---|---|---|
| ヘッダと実装の分離 | `game_board.h` / `game_board.cpp` | 公開する機能と実現方法を分ける |
| `class` | `GameBoard`、`GameRules`、`ConsoleUi` | 責務ごとに状態と操作をまとめる |
| `enum class` | `Mark`、`MoveResult`、`GameResult` | 盤面・操作結果・ゲーム結果を名前で表す |
| `public` / `private` | 各クラスの宣言 | 利用側へ見せる操作と内部状態を分ける |
| コンストラクタ | `GameBoard()`、`GameRules()` | 初期状態を作る |
| `const`メンバ関数 | `markAt()`、`currentTurn()`、`gameResult()` | 状態を変更しない読み取り操作を示す |
| 参照 | `const GameBoard&`、`std::istream&` | コピーせず既存オブジェクトを扱う |
| `std::array` | 3×3の`cells_` | サイズが固定の盤面を表す |
| `std::size_t` | 行・列・盤面サイズ | 添字とサイズを扱う |
| 標準入出力 | `std::cin`、`std::cout`、`std::istream`、`std::ostream` | コンソールUIとテスト用ストリーム |
| `static`メンバ関数 | `ConsoleUi::parseMoveInput()` | UIインスタンス状態に依存しない入力変換 |
| 戻り値による通知 | `MoveResult` | 成功・拒否理由を呼び出し側へ返す |
| 名前空間 | `.cpp`内の無名名前空間 | ファイル内部だけで使う補助関数を閉じ込める |
| 条件分岐とループ | `switch`、`if`、`for`、`while` | 入力、勝敗判定、盤面表示、ゲームループ |
| CMake | `add_library`、`add_executable`、`add_test` | 複数ソースとテストをビルド・実行する |

> 初学者向け: 表にある用語を一度に覚える必要はありません。以下の章で、実際にどこで使われているかを追ってください。

## 2. プログラム全体の構成

実行時の大まかな依存関係は次のとおりです。

```text
main
 ↓
ConsoleUi
 ↓
GameRules
 ↓
GameBoard
```

| クラス | 担当すること | 担当しないこと | 分離する理由 |
|---|---|---|---|
| `GameBoard` | 3×3盤面の保持、配置、参照、初期化 | 手番、勝敗、入力、画面表示 | 盤面というデータだけを小さく検証できる |
| `GameRules` | 手番、勝敗、引き分け、終了後拒否、再開始 | コンソール入出力 | ルールをUIから独立してテストできる |
| `ConsoleUi` | 入力解析、表示、再開始確認 | 盤面の直接変更、勝敗判定 | 表示方法の変更をゲーム規則へ持ち込まない |

この分離のおかげで、現在の「1〜9の番号入力」や番号盤面の表示は`ConsoleUi`中心で実装されています。`GameRules`は引き続き行・列を受け取り、`GameBoard`は盤面だけを管理します。

> 設計上の補足: これは難しいパターン名を当てはめるための構造ではありません。変更理由が違うコードを分け、テストしやすくするための実用的な分割です。

## 3. `main.cpp` 解説

対象: [`src/main.cpp`](../src/main.cpp)

```cpp
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    ConsoleUi ui(std::cin, std::cout);
    ui.run();
    return 0;
}
```

| 行・要素 | 説明 |
|---|---|
| `int main()` | ネイティブアプリケーションの開始地点です。`int`は終了コードを返す型です。 |
| `#ifdef _WIN32` | Windowsでコンパイルする場合だけ中のコードを有効にするプリプロセッサ条件です。 |
| `SetConsoleOutputCP(CP_UTF8)` | Windowsコンソールの出力コードページをUTF-8へ設定します。日本語の文字化け対策です。 |
| `SetConsoleCP(CP_UTF8)` | Windowsコンソールの入力コードページもUTF-8へ設定します。 |
| `ConsoleUi ui(std::cin, std::cout)` | 標準入力・標準出力を使うUIオブジェクトを作ります。 |
| `ui.run()` | ゲームループを開始します。 |
| `return 0` | 正常終了をOSへ伝えます。 |

### なぜ`main.cpp`にゲームロジックを書かないのか

`main.cpp`は起動設定とオブジェクトの接続だけを担当しています。ここに勝敗判定や盤面更新を書き始めると、コンソールがなくても検証したいルールまで標準入力・標準出力へ結び付いてしまいます。

`std::cin`は標準入力、`std::cout`は標準出力です。これらは`ConsoleUi`へ渡され、テスト時には文字列ストリームへ置き換えられます。

## 4. `GameBoard` 解説

対象: [`src/game_board.h`](../src/game_board.h)、[`src/game_board.cpp`](../src/game_board.cpp)

### `Mark`と`MoveResult`

```cpp
enum class Mark {
    Empty,
    Circle,
    Cross,
};

enum class MoveResult {
    Accepted,
    OutOfBounds,
    Occupied,
    InvalidMark,
    GameFinished,
};
```

- `Mark`は各マスの状態です。画面上の`o` / `x`は`ConsoleUi`での表示であり、ドメイン側では`Circle` / `Cross`という名前を使います。
- `MoveResult`は操作結果です。`GameBoard`が返すのは`Accepted`、`OutOfBounds`、`Occupied`、`InvalidMark`です。`GameFinished`はゲーム全体を知る`GameRules`が返します。
- `enum class`は列挙値を型として扱います。例えば`Mark::Circle`と`GameResult::CircleWon`を取り違えにくくなります。

### 固定長の3×3盤面

```cpp
static constexpr std::size_t kBoardSize = 3;

std::array<std::array<Mark, kBoardSize>, kBoardSize> cells_;
```

| 要素 | 説明 |
|---|---|
| `static constexpr` | クラス全体で共有する、コンパイル時に決まる定数です。 |
| `std::size_t` | 添字やサイズを表す標準の符号なし整数型です。 |
| `std::array` | 要素数が固定の配列です。外側が行、内側が列を表します。 |
| `cells_` | 末尾の`_`は、このプロジェクトで内部メンバを識別しやすくする命名です。 |

### コンストラクタと`reset()`

```cpp
GameBoard::GameBoard() {
    reset();
}

void GameBoard::reset() {
    for (auto& row : cells_) {
        row.fill(Mark::Empty);
    }
}
```

行ごとの説明:

1. `GameBoard::GameBoard()`は`GameBoard`生成時に呼ばれるコンストラクタです。
2. コンストラクタ自身で9マスを並べて初期化せず、`reset()`を再利用しています。
3. `auto& row`の`&`は、配列内の行そのものへの参照です。コピーした行を変更しても元の盤面は変わらないため、ここでは参照が必要です。
4. `fill(Mark::Empty)`はその行の3マスをすべて`Empty`へ設定します。

### `markAt()`は読み取り専用

```cpp
Mark GameBoard::markAt(std::size_t row, std::size_t column) const {
    return cells_.at(row).at(column);
}
```

- 末尾の`const`は、このメンバ関数が`cells_`を変更しないことを表します。
- `std::array::at()`は範囲外の添字を検出します。この実装では、配置操作の範囲外チェックは`placeMark()`で行い、読み取りで誤った添字を渡した場合は`at()`に任せています。

### `placeMark()`の拒否順序

```cpp
if (row >= kBoardSize || column >= kBoardSize) {
    return MoveResult::OutOfBounds;
}

if (mark == Mark::Empty) {
    return MoveResult::InvalidMark;
}

Mark& cell = cells_[row][column];
if (cell != Mark::Empty) {
    return MoveResult::Occupied;
}

cell = mark;
return MoveResult::Accepted;
```

| 段階 | 理由 |
|---|---|
| 範囲確認 | 範囲外の配列アクセスを防ぐため |
| `Empty`拒否 | 「何も置かない」は有効な手ではないため |
| 使用済み確認 | 既存の記号を上書きしないため |
| 配置 | すべての条件を満たした場合だけ1マスを変更する |

> 初学者向け: `Mark& cell`はマスへの別名です。`cell = mark`は、実際には`cells_[row][column]`を書き換えます。

## 5. `GameRules` 解説

対象: [`src/game_rules.h`](../src/game_rules.h)、[`src/game_rules.cpp`](../src/game_rules.cpp)

### `GameBoard`を内部で利用する構成

```cpp
private:
    GameBoard board_;
    Mark currentTurn_;
```

`GameRules`は盤面と手番を持ち、1ゲーム分の状態をまとめます。UIは`GameRules`を経由して操作し、`GameBoard::placeMark()`を直接呼びません。

### ゲーム結果の型

```cpp
enum class GameResult {
    InProgress,
    CircleWon,
    CrossWon,
    Draw,
};
```

`GameResult`は「まだ続く」「Circle勝利」「Cross勝利」「引き分け」を区別します。`bool`だけでは、誰が勝ったかや引き分けかを表現できません。

### 初期手番と読み取り関数

```cpp
GameRules::GameRules()
    : currentTurn_(Mark::Circle) {}

Mark GameRules::currentTurn() const {
    return currentTurn_;
}

const GameBoard& GameRules::board() const {
    return board_;
}
```

- `: currentTurn_(Mark::Circle)`はメンバ初期化子リストです。コンストラクタ本体に入る前に初期手番を設定します。
- `currentTurn()`は値を返します。`Mark`は小さな値型なのでコピーで問題ありません。
- `board()`は`const GameBoard&`を返します。盤面全体をコピーせず、呼び出し側には読み取り専用として公開します。

### 有効手だけゲームを進める

```cpp
MoveResult GameRules::placeMark(std::size_t row, std::size_t column) {
    if (gameResult() != GameResult::InProgress) {
        return MoveResult::GameFinished;
    }

    const MoveResult result = board_.placeMark(row, column, currentTurn_);
    if (result == MoveResult::Accepted && gameResult() == GameResult::InProgress) {
        currentTurn_ = otherPlayer(currentTurn_);
    }
    return result;
}
```

行ごとの考え方:

1. 終局済みなら`GameFinished`を返します。盤面も手番も変更しません。
2. 進行中なら、現在の手番の記号で`GameBoard::placeMark()`を呼びます。
3. `Accepted`以外、例えば`Occupied`なら手番を交代しません。
4. 配置後に勝利・引き分けが確定していない場合だけ、`otherPlayer()`で手番を交代します。

この処理は、**GameBoardは「置けるか」を判断し、GameRulesは「ゲームを進めるか」を判断する**という責務分離を表しています。

### 勝利判定と引き分け判定

```cpp
constexpr std::array<WinningLine, 8> kWinningLines{{
    {{{0, 0}, {0, 1}, {0, 2}}},
    // 中略: 横3本、縦3本、斜め2本
}};
```

`kWinningLines`には横3列、縦3列、斜め2列の合計8本を定義しています。`hasWinningLine()`は各列について3マスすべてが同じ`Mark`かを調べます。

```cpp
GameResult GameRules::gameResult() const {
    if (hasWinningLine(board_, Mark::Circle)) {
        return GameResult::CircleWon;
    }
    if (hasWinningLine(board_, Mark::Cross)) {
        return GameResult::CrossWon;
    }
    return isBoardFull(board_) ? GameResult::Draw : GameResult::InProgress;
}
```

ここでは勝利を先に確認し、勝者がいない場合だけ満杯盤面を`Draw`とします。この順番により、勝利手で盤面も満杯になった場合でも引き分けにしません。

### 再開始

```cpp
void GameRules::restart() {
    board_.reset();
    currentTurn_ = Mark::Circle;
}
```

盤面を空にし、手番をCircleへ戻します。盤面が空なので、次回の`gameResult()`は`InProgress`になります。

## 6. `ConsoleUi` 解説

対象: [`src/console_ui.h`](../src/console_ui.h)、[`src/console_ui.cpp`](../src/console_ui.cpp)

### 入出力ストリームをコンストラクタで受け取る理由

```cpp
ConsoleUi::ConsoleUi(std::istream& input, std::ostream& output)
    : input_(input), output_(output) {}
```

- 実行時は`main.cpp`が`std::cin`と`std::cout`を渡します。
- テストでは`std::istringstream`と`std::ostringstream`を渡します。
- そのため、キーボードや画面を実際に操作せず、文字列だけで`run()`を検証できます。

`std::istream&`と`std::ostream&`の`&`は参照です。ストリームはコピーせず、渡された入力元・出力先そのものを使います。

### `run()`の役割

`run()`はゲームの繰り返し処理です。進行中は盤面を表示して入力を受け取り、終局後は結果表示と再開始確認を行います。

```cpp
while (rules.gameResult() == GameResult::InProgress) {
    displayBoard(rules);
    // 入力を読み、parseMoveInput()で変換し、rules.placeMark()を呼ぶ
}
```

UIは`GameRules::placeMark()`の戻り値を受け取り、拒否された場合に`displayMoveError()`でユーザー向けの文章へ変換します。勝敗そのものはUIで計算しません。

### `parseMoveInput()`と`static`

```cpp
static bool parseMoveInput(
    const std::string& input,
    std::size_t& row,
    std::size_t& column);
```

`parseMoveInput()`は`ConsoleUi`の`input_`や`output_`を使わないため、`static`メンバ関数になっています。`ConsoleUi`オブジェクトを作らなくても、`ConsoleUi::parseMoveInput(...)`として呼べます。

```cpp
const std::size_t cellIndex = static_cast<std::size_t>(inputCellNumber - 1);
row = cellIndex / GameBoard::kBoardSize;
column = cellIndex % GameBoard::kBoardSize;
```

現在のUIは1〜9の単一番号を受け取ります。

| 入力 | `cellIndex` | `row` | `column` |
|---|---:|---:|---:|
| `1` | 0 | 0 | 0 |
| `5` | 4 | 1 | 1 |
| `9` | 8 | 2 | 2 |

- `static_cast<std::size_t>`は、確認済みの正の値を`std::size_t`へ明示的に変換しています。
- `/`は行番号、`%`は列番号を求めます。
- 空文字列、`1 2`のような余分な入力、`0`、`10`は拒否します。

### UIとロジックを分離する理由

画面上の`o` / `x`、番号盤面、エラーメッセージはUI固有の表現です。一方、GameRulesは`Mark::Circle` / `Mark::Cross`と行・列で処理します。これにより表示を変更しても、勝敗判定を変更する必要がありません。

## 7. ヘッダ（`.h`）と実装（`.cpp`）の読み方

このプロジェクトでは、クラスごとに主に`.h`と`.cpp`を分けています。

| ファイル | 読む観点 | 例 |
|---|---|---|
| `.h` | 外部から何ができるか | `GameRules::placeMark()`、`ConsoleUi::run()` |
| `.cpp` | それをどう実現しているか | 勝利列の走査、入力解析、画面出力 |

例えば[`game_rules.h`](../src/game_rules.h)には、利用者が呼べる公開操作が書かれています。

```cpp
Mark currentTurn() const;
const GameBoard& board() const;
GameResult gameResult() const;
MoveResult placeMark(std::size_t row, std::size_t column);
void restart();
```

一方、[`game_rules.cpp`](../src/game_rules.cpp)には、勝利列`kWinningLines`や`hasWinningLine()`などの詳細があります。

### include guard

```cpp
#ifndef GAME_BOARD_H
#define GAME_BOARD_H

// 宣言

#endif
```

このプロジェクトのヘッダは`#ifndef` / `#define` / `#endif`によるinclude guardを使っています。同じヘッダが複数回`#include`されても、宣言が重複しないようにする仕組みです。

## 8. `const`と参照

### `const`メンバ関数

```cpp
Mark GameBoard::markAt(std::size_t row, std::size_t column) const;
GameResult GameRules::gameResult() const;
```

末尾の`const`は、関数がそのオブジェクトの状態を変更しないことを示します。読み取り専用の操作だと分かりやすくなり、`const GameRules rules;`のような読み取り専用オブジェクトにも使えます。

### `const GameBoard&`

```cpp
const GameBoard& GameRules::board() const;
```

- `&`は参照であり、盤面全体をコピーしません。
- 先頭の`const`は、返された参照から盤面を変更できないことを表します。
- UIは盤面を読めますが、直接配置はできません。

### `std::istream&`と`std::ostream&`

```cpp
ConsoleUi(std::istream& input, std::ostream& output);
```

入力・出力ストリームは大きく、コピーも想定されていません。参照で受け取ることで、実行時は`std::cin` / `std::cout`、テスト時は文字列ストリームを利用できます。

### 値渡しとの違い

`Mark`や`MoveResult`のような小さな列挙値は、`Mark currentTurn() const`のように値で返しています。コピーの負担が小さく、呼び出し側が独立した値として扱えるためです。

## 9. `enum class`の使い方

このプロジェクトでは3つの列挙型があります。

| 型 | 値 | 何を表すか |
|---|---|---|
| `Mark` | `Empty` / `Circle` / `Cross` | マスまたは手番 |
| `MoveResult` | `Accepted`など5種類 | 配置操作の結果と拒否理由 |
| `GameResult` | `InProgress`など4種類 | ゲーム全体の結果 |

### なぜ`bool`だけで返さないのか

`true` / `false`だけでは、「失敗した」ことしか分かりません。例えば`MoveResult::Occupied`と`MoveResult::OutOfBounds`は、UIが異なる案内文を表示する必要があります。

```cpp
switch (result) {
case MoveResult::Occupied:
    output_ << "そのマスは使用済みです。別のマスを選んでください。\n";
    break;
case MoveResult::GameFinished:
    output_ << "ゲームは終了しています。再開始するか終了してください。\n";
    break;
// 他の結果も処理
}
```

`enum class`は`MoveResult::Accepted`のように型名付きで書くため、別の状態型と混同しにくい点も利点です。

## 10. テストコードの読み方

対象: [`tests/`](../tests/)

テストは、よく次の3段階で読めます。

1. **Arrange**: テスト対象と前提状態を用意する
2. **Act**: 操作を実行する
3. **Assert**: 結果を`assert`で確認する

### GameBoard単体テスト

```cpp
GameBoard board;                                      // Arrange
const MoveResult result = board.placeMark(1, 1, Mark::Empty);  // Act
assert(result == MoveResult::InvalidMark);            // Assert
assertAllCellsAreEmpty(board);                         // Assert
```

[`game_board_test.cpp`](../tests/game_board_test.cpp)は、盤面だけを直接操作します。配置、使用済み拒否、範囲外、`reset()`を確認します。

### GameRules単体テスト

[`game_rules_test.cpp`](../tests/game_rules_test.cpp)は、手番、全8勝利列、引き分け、終了後拒否、再開始を確認します。例えば、終了後拒否では`GameFinished`だけでなく、盤面と手番が変わらないことも確認しています。

### ConsoleUiテスト

[`console_ui_test.cpp`](../tests/console_ui_test.cpp)は、`std::istringstream`を入力、`std::ostringstream`を出力として渡します。これにより実コンソールを使わず、1〜9の変換、不正入力、表示文、レイアウトを確認できます。

### 結合テスト

[`game_integration_test.cpp`](../tests/game_integration_test.cpp)は、`ConsoleUi::run()`へ連続入力を渡します。UIが入力を解析し、GameRulesを通してGameBoardを更新し、結果を表示する一連の動作を確認します。

| 種類 | 主な目的 |
|---|---|
| 単体テスト | 1つのクラス・関数の契約を素早く確認する |
| 結合テスト | 入力・状態遷移・表示の接続を確認する |

テストコードは「実装の検査」だけでなく、入力例・期待結果を示す仕様の具体例でもあります。

## 11. `CMakeLists.txt` 解説

対象: [`CMakeLists.txt`](../CMakeLists.txt)

### プロジェクトとC++17

```cmake
cmake_minimum_required(VERSION 3.20)
project(tic_tac_toe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
```

- `cmake_minimum_required`は必要なCMakeの最低バージョンです。
- `project`はプロジェクト名と使用言語を定義します。
- `CMAKE_CXX_STANDARD 17`はC++17を指定します。
- `CMAKE_CXX_STANDARD_REQUIRED ON`は、C++17を使えないコンパイラ設定へ黙って下げないための指定です。
- `CMAKE_CXX_EXTENSIONS OFF`は、コンパイラ固有拡張より標準C++を優先します。

### ライブラリとアプリケーション

```cmake
add_library(tic_tac_toe_core
    src/console_ui.cpp
    src/game_board.cpp
    src/game_rules.cpp
)
target_include_directories(tic_tac_toe_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(tic_tac_toe
    src/main.cpp
)
target_link_libraries(tic_tac_toe PRIVATE tic_tac_toe_core)
```

- `add_library`はゲームの中心コードを`tic_tac_toe_core`としてまとめます。
- `target_include_directories`は、`#include "game_rules.h"`などを解決するために`src`をインクルードパスへ加えます。
- `add_executable`は`main.cpp`から実行ファイル`tic_tac_toe`を作ります。
- `target_link_libraries`はアプリがcoreライブラリを使うことを宣言します。

> このCMakeLists.txtには`target_sources`や`enable_testing`はありません。代わりに、ソースは`add_library` / `add_executable`へ直接列挙し、テスト機能は`include(CTest)`で有効化しています。

### CTest登録

```cmake
include(CTest)

if(BUILD_TESTING)
    add_executable(game_rules_tests
        tests/game_rules_test.cpp
    )
    target_link_libraries(game_rules_tests PRIVATE tic_tac_toe_core)
    add_test(NAME game_rules COMMAND game_rules_tests)
endif()
```

同じ形で`game_board`、`console_ui`、`game_integration`も登録されています。

```text
CMake
 ↓
Ninja
 ↓
g++
 ↓
tic_tac_toe.exe と各テストexe

CTest
 ↓
game_board / game_rules / console_ui / game_integration
```

## 12. プログラム実行時の処理フロー

### 注意: 現在の`1 2`入力は無効

現在のUIは「1〜9の番号を1つだけ」受け付けます。そのため、`1 2`と入力すると`parseMoveInput()`は余分な入力を検出し、`GameRules::placeMark()`までは進みません。

```cpp
if (!(parser >> inputCellNumber) || parser >> extraInput) {
    return false;
}
```

これは以前の行・列入力ではなく、現在の番号入力仕様に合わせた動作です。

### 有効な例: `2`を入力した場合

```text
ConsoleUi
 ↓
parseMoveInput("2")
 ↓  row=0, column=1
GameRules::placeMark(0, 1)
 ↓
GameBoard::placeMark(0, 1, currentTurn)
 ↓
MoveResult::Accepted
 ↓
GameRulesが勝敗を確認し、進行中なら手番交代
 ↓
ConsoleUiが盤面と次の手番を表示
```

`ConsoleUi`は番号を座標へ変換するだけです。配置可能か、勝利か、手番を交代するかは`GameRules`と`GameBoard`が判断します。

## 13. 勝利までの処理を追跡

次は、画面上で`o`が上段をそろえる例です。番号入力は`1, 4, 2, 5, 3`です。

| 入力 | 配置される記号 | 盤面の主な変化 | `currentTurn()` | `gameResult()` |
|---:|---|---|---|---|
| 開始 | - | 全マス`Empty` | `Circle` | `InProgress` |
| `1` | Circle | `(0,0)`へCircle | Cross | `InProgress` |
| `4` | Cross | `(1,0)`へCross | Circle | `InProgress` |
| `2` | Circle | `(0,1)`へCircle | Cross | `InProgress` |
| `5` | Cross | `(1,1)`へCross | Circle | `InProgress` |
| `3` | Circle | `(0,2)`へCircle | Circleのまま | `CircleWon` |

最後の`3`では、上段の3マスがCircleになります。`GameRules::placeMark()`は配置後に`gameResult()`を確認し、`InProgress`ではないため手番を交代しません。

画面表示の`o`は`Mark::Circle`、`x`は`Mark::Cross`に対応します。表示用の文字と内部状態の名前を分けている点に注意してください。

## 14. この設計から学べること

### 単一責任

- `GameBoard`は盤面だけを扱います。
- `GameRules`はゲームの進行規則を扱います。
- `ConsoleUi`は入力と表示を扱います。

各クラスに「担当しないこと」があるため、コードを読むときの入口が明確です。

### 関心の分離と依存方向

UIはGameRulesに依存し、GameRulesはGameBoardに依存します。逆方向の依存はありません。画面の文字列を変えてもGameBoardのテストは変えずに済みます。

### テストしやすい設計

`ConsoleUi`が`std::istream&` / `std::ostream&`を受け取るため、実コンソールなしでテストできます。`GameRules`がUIへ依存しないため、勝敗判定を文字列出力なしで確認できます。

### enumによる状態表現

`MoveResult`や`GameResult`は、成功・失敗を単純な真偽値で済ませず、理由や結果を名前で表現しています。これにより、UIが適切な案内を表示できます。

## 15. 自分で試す練習問題

以下は現状のコードを読む・小さく変更するための課題です。変更後は関連テストも実行してください。

| 課題 | 見るべきファイル | 学べること |
|---|---|---|
| 1. `parseMoveInput("5")`の結果を紙に書き、行・列を説明する | `src/console_ui.cpp`、`tests/console_ui_test.cpp` | `/`と`%`による番号→座標変換 |
| 2. `0`、`10`、`1 extra`の入力拒否テストを読み、理由を説明する | `tests/console_ui_test.cpp` | 入力解析と境界値テスト |
| 3. 再開始確認で`y`でも`n`でもない文字列を渡すテストを追加する | `src/console_ui.cpp`、`tests/console_ui_test.cpp` | `while`ループと入出力テスト |
| 4. 使用済みマスの案内文を変更し、テスト期待値も更新する | `src/console_ui.cpp`、`tests/console_ui_test.cpp` | UI文字列と回帰テスト |
| 5. `GameBoard::reset()`後に全マスが`Empty`である理由を説明する | `src/game_board.cpp`、`tests/game_board_test.cpp` | `std::array`、範囲for、状態初期化 |
| 6. 斜め勝利の1パターンをテストで追跡する | `src/game_rules.cpp`、`tests/game_rules_test.cpp` | 固定配列の勝利列とループ |
| 7. `GameFinished`時に盤面と手番が変わらない確認を読んで説明する | `tests/game_rules_test.cpp`、`tests/game_integration_test.cpp` | 不変条件と拒否結果 |
| 8. `CMakeLists.txt`へ新しいテストexeを追加する手順を、既存の4テストを参考に書き出す | `CMakeLists.txt` | `add_executable`、`target_link_libraries`、`add_test` |

> 発展課題: 盤面サイズを変える場合、`GameBoard::kBoardSize`だけでは不十分です。`GameRules`の`kWinningLines`やUIの1〜9入力・表示も3×3前提です。まず依存箇所を洗い出してから変更計画を立ててください。

## まとめ

このプロジェクトでは、C++の文法要素を単独で使うのではなく、役割分担・戻り値・テスト・ビルド設定の中で使っています。まずは`GameBoard`の小さなテストから読み、次に`GameRules`、最後に`ConsoleUi`と結合テストへ進むと、依存方向に沿って理解しやすくなります。
