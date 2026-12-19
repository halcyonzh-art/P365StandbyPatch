P365StandbyFix —— 耐固件升级版（插件）
=====================================
作用：和之前的二进制补丁相同（阅读时禁止空闲待机，电源键休眠不受影响），
但是是 NickelHook 插件：按函数名挂钩，不修改 libnickel，固件升级后一般仍然有效。
失败保护：若安装后 Nickel 在 10 秒内崩溃，插件会自动卸载自己。

【重要】尚未在真机上测试。安装前请：
 1) 备份 .kobo/KoboReader.sqlite
 2) 先用旧补丁包里的 undo/KoboRoot.tgz 还原 libnickel（重启确认正常），
    再装本插件。两者不要同时装。

【构建（只需做一次，全程点网页）】
 1) 注册/登录 github.com，右上角 + → New repository，名字随意（如 p365fix），Public，创建。
 2) 在新仓库页面点 "uploading an existing file"，把本文件夹里【所有内容】
    （含隐藏文件夹 .github，Mac 上按 Cmd+Shift+. 显示隐藏文件）拖进去，Commit。
 3) 点顶部 Actions，等 Build 变绿（约 2~5 分钟）。
 4) 点进这次运行，页面底部 Artifacts 下载 P365StandbyFix-KoboRoot（zip），解压得到 KoboRoot.tgz。
 若变红，把报错截图/文字发给我。

【安装】
 把 KoboRoot.tgz 放到 Kobo 的 .kobo/ 目录，弹出，设备自动重启安装（电量要足）。

【卸载】
 在 Kobo 根目录新建一个名为 p365standbyfix_uninstall 的空文件，重启即卸载。

【代价】阅读时不再进入待机，WiFi 关闭状态下耗电会比原来高一些（与二进制补丁相同）。
