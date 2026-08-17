from pathlib import Path

from pptx import Presentation
from pptx.enum.shapes import MSO_SHAPE
from pptx.enum.text import MSO_ANCHOR, PP_ALIGN
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor


OUTPUT_PATH = Path(__file__).with_name("cc_sdd_codex_learning_report.pptx")

NAVY = RGBColor(17, 45, 78)
BLUE = RGBColor(44, 103, 176)
TEAL = RGBColor(30, 134, 132)
GREEN = RGBColor(63, 137, 89)
ORANGE = RGBColor(209, 120, 39)
RED = RGBColor(191, 72, 61)
PURPLE = RGBColor(107, 77, 154)
LIGHT_BLUE = RGBColor(230, 239, 249)
LIGHT_TEAL = RGBColor(226, 244, 242)
LIGHT_GRAY = RGBColor(243, 246, 249)
MID_GRAY = RGBColor(104, 116, 128)
DARK = RGBColor(35, 42, 50)
WHITE = RGBColor(255, 255, 255)

FONT = "Yu Gothic"


def set_text(frame, text, size=18, color=DARK, bold=False, align=PP_ALIGN.LEFT):
    frame.clear()
    paragraph = frame.paragraphs[0]
    paragraph.alignment = align
    run = paragraph.add_run()
    run.text = text
    run.font.name = FONT
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.color.rgb = color
    return paragraph


def add_textbox(slide, x, y, w, h, text, size=18, color=DARK, bold=False,
                align=PP_ALIGN.LEFT, fill=None, line=None, margin=0.08):
    shape = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    shape.text_frame.margin_left = Inches(margin)
    shape.text_frame.margin_right = Inches(margin)
    shape.text_frame.margin_top = Inches(margin)
    shape.text_frame.margin_bottom = Inches(margin)
    shape.text_frame.vertical_anchor = MSO_ANCHOR.MIDDLE
    set_text(shape.text_frame, text, size, color, bold, align)
    if fill:
        shape.fill.solid()
        shape.fill.fore_color.rgb = fill
    else:
        shape.fill.background()
    if line:
        shape.line.color.rgb = line
    else:
        shape.line.fill.background()
    return shape


def add_box(slide, x, y, w, h, title, body="", color=BLUE, fill=LIGHT_BLUE,
            title_size=18, body_size=13):
    shape = slide.shapes.add_shape(
        MSO_SHAPE.ROUNDED_RECTANGLE, Inches(x), Inches(y), Inches(w), Inches(h)
    )
    shape.fill.solid()
    shape.fill.fore_color.rgb = fill
    shape.line.color.rgb = color
    shape.line.width = Pt(1.3)
    tf = shape.text_frame
    tf.clear()
    tf.margin_left = tf.margin_right = Inches(0.12)
    tf.margin_top = tf.margin_bottom = Inches(0.08)
    p = tf.paragraphs[0]
    p.alignment = PP_ALIGN.CENTER
    r = p.add_run()
    r.text = title
    r.font.name = FONT
    r.font.size = Pt(title_size)
    r.font.bold = True
    r.font.color.rgb = color
    if body:
        p = tf.add_paragraph()
        p.alignment = PP_ALIGN.CENTER
        p.space_before = Pt(5)
        r = p.add_run()
        r.text = body
        r.font.name = FONT
        r.font.size = Pt(body_size)
        r.font.color.rgb = DARK
    return shape


def add_bullets(slide, x, y, w, h, bullets, size=17, color=DARK, bullet_color=None):
    shape = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = shape.text_frame
    tf.clear()
    tf.word_wrap = True
    tf.margin_left = Inches(0.04)
    tf.margin_right = Inches(0.04)
    for index, item in enumerate(bullets):
        if isinstance(item, tuple):
            text, level = item
        else:
            text, level = item, 0
        p = tf.paragraphs[0] if index == 0 else tf.add_paragraph()
        p.text = text
        p.level = level
        p.font.name = FONT
        p.font.size = Pt(size - level * 1)
        p.font.color.rgb = color
        p.space_after = Pt(7 if level == 0 else 4)
        p.bullet = True
    return shape


def add_title(slide, number, title, subtitle=None):
    band = slide.shapes.add_shape(MSO_SHAPE.RECTANGLE, 0, 0, Inches(13.333), Inches(0.72))
    band.fill.solid()
    band.fill.fore_color.rgb = NAVY
    band.line.fill.background()
    add_textbox(slide, 0.38, 0.09, 0.7, 0.35, f"{number:02}", 16, WHITE, True, PP_ALIGN.CENTER)
    add_textbox(slide, 1.05, 0.08, 11.8, 0.4, title, 25, WHITE, True)
    if subtitle:
        add_textbox(slide, 0.48, 0.78, 12.2, 0.3, subtitle, 11, MID_GRAY)


def add_footer(slide, source):
    slide.shapes.add_shape(
        MSO_SHAPE.RECTANGLE, 0, Inches(7.20), Inches(13.333), Inches(0.30)
    ).fill.solid()
    footer = slide.shapes[-1]
    footer.fill.fore_color.rgb = LIGHT_GRAY
    footer.line.fill.background()
    add_textbox(slide, 0.34, 7.22, 12.65, 0.2, f"根拠: {source}", 8.5, MID_GRAY)


def add_arrow(slide, x, y, w=0.38, color=BLUE):
    add_textbox(slide, x, y, w, 0.38, "→", 24, color, True, PP_ALIGN.CENTER)


def add_table(slide, x, y, w, h, headers, rows, widths=None, font_size=12):
    table_shape = slide.shapes.add_table(
        len(rows) + 1, len(headers), Inches(x), Inches(y), Inches(w), Inches(h)
    )
    table = table_shape.table
    if widths:
        for column, width in zip(table.columns, widths):
            column.width = Inches(width)
    for col, header in enumerate(headers):
        cell = table.cell(0, col)
        cell.fill.solid()
        cell.fill.fore_color.rgb = NAVY
        set_text(cell.text_frame, header, font_size, WHITE, True, PP_ALIGN.CENTER)
    for row_index, row in enumerate(rows, start=1):
        for col, value in enumerate(row):
            cell = table.cell(row_index, col)
            cell.fill.solid()
            cell.fill.fore_color.rgb = WHITE if row_index % 2 else LIGHT_GRAY
            set_text(cell.text_frame, value, font_size, DARK, False,
                     PP_ALIGN.LEFT if col else PP_ALIGN.CENTER)
    return table


def add_cover_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    bg = slide.background.fill
    bg.solid()
    bg.fore_color.rgb = NAVY
    add_textbox(slide, 0.7, 1.10, 11.9, 0.8, "Codex + cc-sdd による", 30, WHITE, True, PP_ALIGN.CENTER)
    add_textbox(slide, 0.7, 1.95, 11.9, 0.8, "仕様駆動開発の学習・検証報告", 30, WHITE, True, PP_ALIGN.CENTER)
    add_textbox(slide, 1.55, 3.05, 10.2, 0.4,
                "題材: C++17 / CMake / CTest によるコンソール〇×ゲーム",
                16, RGBColor(215, 229, 246), False, PP_ALIGN.CENTER)

    labels = [("仕様", TEAL), ("設計", BLUE), ("タスク", PURPLE), ("実装", ORANGE), ("検証", GREEN), ("Git", RED)]
    start_x = 1.10
    for index, (label, color) in enumerate(labels):
        add_box(slide, start_x + index * 1.85, 4.2, 1.45, 0.78, label, color=color, fill=WHITE,
                title_size=17)
        if index < len(labels) - 1:
            add_arrow(slide, start_x + 1.46 + index * 1.85, 4.38, 0.35, RGBColor(208, 222, 239))
    add_textbox(slide, 1.1, 5.55, 11.1, 0.55,
                "AIによる作成・実行支援と、人による承認・レビューを組み合わせた開発プロセスを検証",
                16, RGBColor(215, 229, 246), False, PP_ALIGN.CENTER)
    add_textbox(slide, 0.48, 7.12, 12.2, 0.18,
                "根拠: .kiro/specs/〇×ゲーム/、AGENTS.md、CMakeLists.txt、src/、tests/、git log",
                8.5, RGBColor(186, 208, 235))


def add_scope_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 2, "プロジェクトの到達点と対象範囲", "小規模題材で仕様駆動開発の主要工程を一巡")
    add_box(slide, 0.5, 1.35, 5.7, 3.4, "実装済み", color=GREEN, fill=LIGHT_TEAL)
    add_bullets(slide, 0.76, 1.95, 5.2, 2.6, [
        "3×3盤面、手番、勝敗・引き分け、再開始",
        "無効操作・終了後操作の拒否",
        "1〜9の番号入力と番号対応盤面",
        "GameBoard / GameRules / ConsoleUi",
        "単体テスト3系統 + 結合テスト1系統",
    ], 16)
    add_box(slide, 6.85, 1.35, 5.95, 3.4, "非対象", color=MID_GRAY, fill=LIGHT_GRAY)
    add_bullets(slide, 7.12, 1.95, 5.35, 2.2, [
        "GUI、ネットワーク対戦、AI対戦",
        "戦績保存、永続化、盤面サイズ変更",
        "外部ライブラリを使ったゲーム機能の拡張",
    ], 16)
    add_textbox(slide, 1.0, 5.15, 11.3, 0.36, "最終UIイメージ（表示記号はASCIIの o / x）", 15, NAVY, True, PP_ALIGN.CENTER)
    add_textbox(slide, 2.10, 5.58, 9.1, 0.9,
                "盤面:            マス番号\n o | x |          1 | 2 | 3\n---+---+---      ---+---+---\n   | o |          4 | 5 | 6",
                14, DARK, False, PP_ALIGN.LEFT, fill=LIGHT_GRAY, line=RGBColor(212, 220, 230), margin=0.10)
    add_footer(slide, ".kiro/specs/〇×ゲーム/design.md、src/console_ui.cpp、tests/")


def add_artifact_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 3, "cc-sddの成果物・設定ファイルの全体像")
    add_box(slide, 0.55, 1.35, 2.7, 1.15, ".kiro/settings", "ルール・テンプレート", TEAL, LIGHT_TEAL, 17, 12)
    add_box(slide, 3.55, 1.35, 2.7, 1.15, ".kiro/steering", "プロジェクト共通方針", BLUE, LIGHT_BLUE, 17, 12)
    add_box(slide, 6.55, 1.35, 2.7, 1.15, ".kiro/specs", "個別仕様の証跡", PURPLE, RGBColor(240, 234, 250), 17, 12)
    add_box(slide, 9.55, 1.35, 2.7, 1.15, "AGENTS.md", "AIへの作業指示", ORANGE, RGBColor(252, 240, 226), 17, 12)
    rows = [
        ("settings", "EARS、設計原則、設計レビュー、タスク生成", "開発の型を提供"),
        ("steering", "product / tech / structure", "全機能で共有する判断基準"),
        ("specs", "requirements / design / research / tasks / spec.json", "〇×ゲーム固有の意思決定と進捗"),
        ("AGENTS.md", "承認フロー、UTF-8、読込対象", "Codexの実行ルール"),
    ]
    add_table(slide, 0.8, 3.05, 11.8, 2.45, ["区分", "実際の内容", "役割"], rows,
              widths=[1.65, 6.2, 3.95], font_size=12)
    add_textbox(slide, 0.9, 5.9, 11.5, 0.45,
                "コード以外の判断・方針・仕様もGit管理し、レビュー可能な成果物として残す。",
                17, NAVY, True, PP_ALIGN.CENTER)
    add_footer(slide, ".kiro/settings/、.kiro/steering/、.kiro/specs/〇×ゲーム/、AGENTS.md")


def add_approval_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 4, "承認を挟む仕様駆動開発フロー", "AIの支援と人の判断を工程ごとに分離")
    add_textbox(slide, 0.55, 1.25, 2.1, 0.35, "人が担うこと", 18, NAVY, True, PP_ALIGN.CENTER)
    add_textbox(slide, 0.55, 2.10, 2.1, 0.35, "Codexが担うこと", 18, NAVY, True, PP_ALIGN.CENTER)
    stages = ["要件", "設計", "タスク", "実装", "テスト", "Git"]
    human = ["承認", "承認", "確認", "範囲指定", "レビュー", "実行指示"]
    codex = ["作成支援", "作成支援", "分解", "実装", "実行・報告", "状態確認"]
    for index, stage in enumerate(stages):
        x = 2.9 + index * 1.65
        add_box(slide, x, 0.92, 1.36, 0.55, stage, color=BLUE, fill=LIGHT_BLUE, title_size=15)
        add_box(slide, x, 1.65, 1.36, 0.62, human[index], color=TEAL, fill=LIGHT_TEAL, title_size=12)
        add_box(slide, x, 2.45, 1.36, 0.62, codex[index], color=PURPLE,
                fill=RGBColor(240, 234, 250), title_size=12)
        if index < len(stages) - 1:
            add_arrow(slide, x + 1.35, 1.02, 0.3, NAVY)
    add_box(slide, 0.72, 3.75, 5.85, 1.55, "確認できた運用", "承認・レビュー・ステージ・コミットを段階的に実施", GREEN, LIGHT_TEAL, 19, 14)
    add_box(slide, 6.77, 3.75, 5.85, 1.55, "学び", "tasks.mdの完了状態と spec.json の承認状態を同期する運用が必要", ORANGE, RGBColor(252, 240, 226), 19, 14)
    add_footer(slide, "AGENTS.md、.kiro/specs/〇×ゲーム/spec.json、tasks.md、git log")


def add_requirements_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 5, "要件定義―EARS形式と受入条件の役割")
    rows = [
        ("1", "開始と盤面表示", "1.1〜1.3"),
        ("2", "手番進行と入力制御", "2.1〜2.4"),
        ("3", "勝敗・引き分け・終了後拒否", "3.1〜3.5"),
        ("4", "結果表示と再開始", "4.1〜4.3"),
    ]
    add_table(slide, 0.72, 1.25, 5.15, 3.15, ["要件", "テーマ", "受入条件ID"], rows,
              widths=[0.85, 2.95, 1.35], font_size=13)
    add_textbox(slide, 6.35, 1.20, 6.25, 0.36, "要件IDを後続成果物へ共通利用", 18, NAVY, True, PP_ALIGN.CENTER)
    flow = [("要件ID", TEAL), ("設計", BLUE), ("タスク", PURPLE), ("実装", ORANGE), ("テスト", GREEN)]
    for index, (label, color) in enumerate(flow):
        x = 6.55 + index * 1.18
        add_box(slide, x, 2.05, 0.95, 0.72, label, color=color, fill=WHITE, title_size=12)
        if index < len(flow) - 1:
            add_arrow(slide, x + 0.92, 2.22, 0.25, color)
    add_box(slide, 6.65, 3.35, 5.75, 1.25, "追跡例: 3.5 終了後入力拒否",
            "GameRules → タスク3.3 → game_rules_test / game_integration_test",
            RED, RGBColor(252, 235, 233), 17, 13)
    add_textbox(slide, 0.95, 5.25, 11.65, 0.55,
                "EARS形式により、「いつ」「何が起きたとき」「何をするか」をテスト可能な受入条件へ分解した。",
                17, DARK, False, PP_ALIGN.CENTER)
    add_footer(slide, "requirements.md、.kiro/settings/rules/ears-format.md、design.md、tasks.md")


def add_architecture_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 6, "設計・調査―責務分離を先に決める")
    add_box(slide, 0.62, 1.48, 3.45, 2.15, "ConsoleUi", "入力解析・表示・再開始確認\nゲーム規則は持たない", TEAL, LIGHT_TEAL, 23, 14)
    add_arrow(slide, 4.18, 2.28, 0.55, NAVY)
    add_box(slide, 4.85, 1.48, 3.45, 2.15, "GameRules", "手番・勝敗・引き分け\n終了後拒否・再開始", BLUE, LIGHT_BLUE, 23, 14)
    add_arrow(slide, 8.42, 2.28, 0.55, NAVY)
    add_box(slide, 9.10, 1.48, 3.45, 2.15, "GameBoard", "3×3盤面の保持・配置\n初期化・参照", PURPLE, RGBColor(240, 234, 250), 23, 14)
    add_textbox(slide, 0.65, 4.18, 12.0, 0.36, "設計判断", 18, NAVY, True, PP_ALIGN.CENTER)
    add_bullets(slide, 1.25, 4.62, 11.0, 1.35, [
        "依存方向を ConsoleUi → GameRules → GameBoard の一方向に限定",
        "C++17標準ライブラリのみを使用し、外部依存を追加しない",
        "後から1〜9入力へ変更しても、UI層中心の変更で完結",
    ], 16)
    add_footer(slide, "design.md、research.md、src/game_board.*、src/game_rules.*、src/console_ui.*")


def add_tasks_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 7, "タスク分解―小さな完了単位で実装する")
    tasks = [
        ("1", "基盤", "C++17 / CMake / CTest"),
        ("2", "盤面", "GameBoardと単体テスト"),
        ("3", "規則", "GameRulesと終了判定"),
        ("4", "UI", "ConsoleUiとUIテスト"),
        ("5", "結合", "主要対局シナリオ確認"),
    ]
    colors = [TEAL, BLUE, PURPLE, ORANGE, GREEN]
    for index, (number, title, body) in enumerate(tasks):
        x = 0.60 + index * 2.52
        add_box(slide, x, 1.68, 2.05, 1.55, f"タスク{number}: {title}", body,
                colors[index], WHITE, 17, 12)
        if index < len(tasks) - 1:
            add_arrow(slide, x + 2.07, 2.25, 0.40, colors[index])
    add_table(slide, 1.3, 4.08, 10.75, 1.40,
              ["管理単位", "完了条件", "実際の記録"],
              [("タスク", "ビルド・CTest成功後に完了へ更新", "tasks.mdの全項目が[x]"),
               ("コミット", "レビュー対象ファイルを限定してステージ", "Git履歴が工程・タスク単位")],
              widths=[2.0, 4.7, 4.05], font_size=12)
    add_textbox(slide, 1.0, 5.95, 11.25, 0.42,
                "依存順を明示することで、レビュー対象・変更範囲・検証範囲を小さく保った。",
                17, NAVY, True, PP_ALIGN.CENTER)
    add_footer(slide, "tasks.md、CMakeLists.txt、src/、tests/")


def add_tests_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 8, "テスト戦略―単体テストと結合テストの役割分担")
    rows = [
        ("GameBoard", "盤面", "初期化・配置・拒否・reset"),
        ("GameRules", "規則", "手番・全8勝利列・引き分け・終了後・再開始"),
        ("ConsoleUi", "UI", "1〜9入力・案内・結果・レイアウト"),
        ("Integration", "UI→規則→盤面", "勝利・引き分け・拒否・再開始・終了"),
    ]
    add_table(slide, 0.68, 1.25, 12.0, 2.55, ["テスト", "対象", "主な確認内容"], rows,
              widths=[2.0, 2.25, 7.75], font_size=13)
    add_box(slide, 0.9, 4.35, 3.25, 1.28, "単体テスト", "原因を局所化\n部品ごとの契約を確認", BLUE, LIGHT_BLUE, 20, 13)
    add_arrow(slide, 4.35, 4.78, 0.65, NAVY)
    add_box(slide, 5.05, 4.35, 3.25, 1.28, "結合テスト", "入力・状態・表示の接続を確認", GREEN, LIGHT_TEAL, 20, 13)
    add_arrow(slide, 8.48, 4.78, 0.65, NAVY)
    add_box(slide, 9.18, 4.35, 3.25, 1.28, "CTest", "4実行ファイルを\n一括実行", PURPLE, RGBColor(240, 234, 250), 20, 13)
    add_textbox(slide, 0.9, 6.15, 11.6, 0.35, "最終確認時の結果: 4 / 4 テスト成功", 18, NAVY, True, PP_ALIGN.CENTER)
    add_footer(slide, "CMakeLists.txt、tests/game_board_test.cpp、game_rules_test.cpp、console_ui_test.cpp、game_integration_test.cpp")


def add_defect_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 9, "結合確認で見つけたUI不備と修正")
    steps = [
        ("観測", "範囲外入力が\n形式不正と同じ案内", RED, RGBColor(252, 235, 233)),
        ("原因", "範囲外という理由を\nUIが明示していない", ORANGE, RGBColor(252, 240, 226)),
        ("最小修正", "『入力形式または範囲外』\nと表示", BLUE, LIGHT_BLUE),
        ("回帰確認", "UI単体 + 結合テストで\nabc / 10 を検証", GREEN, LIGHT_TEAL),
    ]
    for index, (title, body, color, fill) in enumerate(steps):
        x = 0.55 + index * 3.18
        add_box(slide, x, 1.65, 2.55, 1.62, title, body, color, fill, 18, 13)
        if index < len(steps) - 1:
            add_arrow(slide, x + 2.58, 2.30, 0.52, NAVY)
    add_box(slide, 1.0, 4.15, 5.38, 1.30, "追加の利用確認で得た改善", "Windows UTF-8、1〜9入力、番号盤面、文字幅の調整", PURPLE, RGBColor(240, 234, 250), 17, 13)
    add_box(slide, 6.95, 4.15, 5.38, 1.30, "学び", "『動く』だけでなく、利用者が拒否理由を理解できるかを確認する", TEAL, LIGHT_TEAL, 17, 13)
    add_footer(slide, "src/console_ui.cpp、tests/console_ui_test.cpp、tests/game_integration_test.cpp、git log")


def add_git_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 10, "Git運用―タスク単位で変更を追跡する")
    commits = [
        ("b4c61d5", "設定", "cc-sdd仕様・設定"),
        ("8d1ecf0", "基盤", "C++17 / CTest"),
        ("203〜ff8", "盤面", "GameBoard"),
        ("039〜ae0", "規則", "GameRules"),
        ("9ab8e0d", "UI", "ConsoleUi"),
        ("7819949", "結合", "主要シナリオ"),
        ("500/f1f/ba4", "改善", "UTF-8・入力・表示"),
    ]
    colors = [TEAL, BLUE, PURPLE, ORANGE, GREEN, RED, NAVY]
    for index, (hash_id, title, body) in enumerate(commits):
        x = 0.42 + index * 1.86
        add_box(slide, x, 1.75, 1.55, 1.48, title, f"{hash_id}\n{body}", colors[index], WHITE, 15, 10)
        if index < len(commits) - 1:
            add_arrow(slide, x + 1.56, 2.28, 0.28, colors[index])
    add_table(slide, 1.0, 4.15, 11.35, 1.35,
              ["運用", "実施内容", "効果"],
              [("レビュー前", "対象ファイルを限定してステージ", "確認範囲を明確化"),
               ("レビュー後", "コミットして origin/main へpush", "履歴とGitHub反映を同期")],
              widths=[2.1, 5.1, 4.15], font_size=12)
    add_textbox(slide, 0.95, 6.05, 11.5, 0.38,
                "現在のHEAD: ba4a601 ／ main と origin/main は同期済み", 17, NAVY, True, PP_ALIGN.CENTER)
    add_footer(slide, "git log --oneline --decorate、git status -sb")


def add_learnings_slide(prs):
    slide = prs.slides.add_slide(prs.slide_layouts[6])
    add_title(slide, 11, "学習結果と今後の活用方針")
    add_box(slide, 0.62, 1.25, 5.85, 4.65, "得られた効果", color=GREEN, fill=LIGHT_TEAL, title_size=21)
    add_bullets(slide, 0.94, 1.92, 5.25, 3.5, [
        "要件IDを起点に、設計・タスク・テストを追跡できた",
        "責務分離により、UI改善を局所化できた",
        "タスク単位のテストとコミットで変更を説明しやすくなった",
        "結合テストと利用確認でUI品質の問題を補足できた",
    ], 15)
    add_box(slide, 6.86, 1.25, 5.85, 4.65, "今後の改善", color=ORANGE, fill=RGBColor(252, 240, 226), title_size=21)
    add_bullets(slide, 7.18, 1.92, 5.25, 3.5, [
        "spec.jsonの承認状態と実際の完了状態を同期する",
        "文字コード・文字幅など環境依存事項を早期に確認する",
        "UI変更時は設計記述・テスト・利用確認を同時に更新する",
        "代表的な結合シナリオを継続的に拡張する",
    ], 15)
    add_textbox(slide, 0.95, 6.25, 11.5, 0.35,
                "結論: AI活用の成果は生成量ではなく、根拠・テスト・履歴を伴う変更として残せたかで評価する。",
                16, NAVY, True, PP_ALIGN.CENTER)
    add_footer(slide, "AGENTS.md、spec.json、tasks.md、tests/、git log")


def main():
    prs = Presentation()
    prs.slide_width = Inches(13.333)
    prs.slide_height = Inches(7.5)
    add_cover_slide(prs)
    add_scope_slide(prs)
    add_artifact_slide(prs)
    add_approval_slide(prs)
    add_requirements_slide(prs)
    add_architecture_slide(prs)
    add_tasks_slide(prs)
    add_tests_slide(prs)
    add_defect_slide(prs)
    add_git_slide(prs)
    add_learnings_slide(prs)
    prs.save(OUTPUT_PATH)
    print(f"Generated {OUTPUT_PATH}")
    print(f"Slides: {len(prs.slides)}")


if __name__ == "__main__":
    main()
