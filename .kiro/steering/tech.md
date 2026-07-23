# Technology Stack

## Architecture

小規模な単一アプリケーションとして構成し、ゲーム状態と入出力を分離しやすい層構造を採用する。初期段階では複雑なフレームワークを導入せず、標準 C++ を中心に実装する。

## Core Technologies

- **Language**: C++17 以上
- **Framework**: なし。必要最小限の標準ライブラリを利用する
- **Runtime**: ネイティブ実行バイナリ

## Key Libraries

- **C++ Standard Library**: 配列、文字列、入出力、アルゴリズムなどの基本機能

## Development Standards

### Type Safety

コンパイル時に型安全性を確保できる C++ の型システムを優先し、暗黙変換やマジックナンバーの多用を避ける。

### Code Quality

責務ごとに関数またはクラスを分離し、ゲームロジック、入出力、状態表現を混在させない。命名は一貫性を優先し、公開インターフェースは意図が読み取れる名前にする。

### Testing

勝敗判定、引き分け判定、入力制御のようなルール部分を優先して検証する。テスト基盤を導入する場合は、ロジックを入出力から分離して単体検証しやすくする。

## Development Environment

### Required Tools

- C++17 以上をサポートするコンパイラ
- Git
- Codex / Kiro ワークフローで利用するローカル開発環境

### Common Commands
```bash
# Build: 使用するコンパイラまたはビルドシステムに合わせて定義する
# Test: テスト基盤導入後に定義する
# Run: 生成した実行ファイルを起動する
```

## Key Technical Decisions

まずは依存を増やさず、標準ライブラリのみで成立する構成を優先する。ビルドシステムやテストフレームワークは、実装量と継続的な保守コストが見合う段階で追加する。

---
_Document standards and patterns, not every dependency_
