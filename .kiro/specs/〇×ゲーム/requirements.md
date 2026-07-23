# Requirements Document

## Project Description (Input)
〇×ゲーム

## Requirements

### Requirement 1: ゲームの開始と盤面表示
**Objective:** As a プレイヤー, I want 対戦をすぐに開始できる初期盤面, so that 追加準備なしで〇×ゲームを始められる

#### Acceptance Criteria
1. **1.1** The system shall 3x3 の盤面を表示し、各マスを未選択状態で初期化する
2. **1.2** The system shall 先手を明示し、ゲーム開始時は〇を先手として設定する
3. **1.3** When プレイヤーがゲームを開始したとき, the system shall 空の盤面と現在の手番表示を同時に提示する

### Requirement 2: 手番進行と入力制御
**Objective:** As a プレイヤー, I want 交互に正しく手を打てること, so that ルールどおりに公平な対戦を行える

#### Acceptance Criteria
1. **2.1** When 現在の手番プレイヤーが空いているマスを選択したとき, the system shall そのマスに現在の手番の記号を配置する
2. **2.2** When 有効な手が確定したとき, the system shall 手番を相手プレイヤーへ切り替える
3. **2.3** If すでに記号が配置されているマスが選択されたとき, then the system shall 盤面を変更せず入力を無効として扱う
4. **2.4** While ゲームが終了していない状態, the system shall 1 手につき 1 マスだけを更新する

### Requirement 3: 勝敗と引き分けの判定
**Objective:** As a プレイヤー, I want 勝敗が自動判定されること, so that 結果を即座に確認できる

#### Acceptance Criteria
1. **3.1** When 同じ記号が横一列にそろったとき, the system shall その記号のプレイヤーを勝者として判定する
2. **3.2** When 同じ記号が縦一列にそろったとき, the system shall その記号のプレイヤーを勝者として判定する
3. **3.3** When 同じ記号が斜め一列にそろったとき, the system shall その記号のプレイヤーを勝者として判定する
4. **3.4** When 9 マスすべてが埋まり、かつ勝者がいないとき, the system shall 引き分けとして判定する
5. **3.5** If 勝敗または引き分けが確定したとき, then the system shall 以降の盤面入力を受け付けない

### Requirement 4: 結果表示と再開始
**Objective:** As a プレイヤー, I want 対戦結果を確認してすぐ再戦できること, so that 繰り返し遊べる

#### Acceptance Criteria
1. **4.1** When 勝者が確定したとき, the system shall 勝者の記号またはプレイヤーを結果として表示する
2. **4.2** When 引き分けが確定したとき, the system shall 引き分けであることを結果として表示する
3. **4.3** When プレイヤーが再開始を要求したとき, the system shall 盤面、結果表示、手番状態を初期値に戻して新しいゲームを開始する
