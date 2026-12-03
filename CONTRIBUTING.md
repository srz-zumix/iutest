# 貢献方法

1. フォークする
1. feature branch を作る
1. 変更するを commit する
1. push
1. プルリクする
1. CI の結果を確認する（重要なのは GitHub Actions です。それ以外は気にしなくて良いです）

必須の status-check ジョブを持つワークフローでは、トリガーの `paths` / `paths-ignore` を使わないでください。
[共通のパス判定ワークフロー](.github/workflows/path-filter.yml)でテストジョブだけをスキップし、status-check はパス判定ジョブにも依存させます。
これにより、対象外の変更でも必須チェックが報告され、パス判定の失敗も検出できます。手動実行ではパスに関係なくテストを実行します。

----

# How To Contribute

1. Fork it ( https://github.com/srz-zumix/iutest )
1. Create your feature branch (git checkout -b my-new-feature)
1. Commit your changes (git commit -am 'Add some feature')
1. Push to the branch (git push origin my-new-feature)
1. Create new Pull Request
1. Please check the result of CI (Important is GitHub Actions. Other than that, you do not have to worry)

Do not use trigger-level `paths` / `paths-ignore` in workflows with required status-check jobs.
Use the [shared path-filter workflow](.github/workflows/path-filter.yml) to skip only the test jobs, and include the path-filter job in the status-check dependencies.
This reports required checks even for unrelated changes and detects path-filter failures. Manual runs execute tests regardless of changed paths.
