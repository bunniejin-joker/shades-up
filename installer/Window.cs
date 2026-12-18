using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Globalization;
using System.IO;
using System.Windows.Forms;
using System.Reflection;

[assembly: AssemblyTitle("Shades Up for Windows PC")]
[assembly: AssemblyDescription("Glasses controls for Kerosene 0.11.1-alpha")]
[assembly: AssemblyCompany("JokerXue")]
[assembly: AssemblyCopyright("2026 JokerXue. AI coding assistance by Iris (ChatGPT).")]
[assembly: AssemblyVersion("0.1.0.0")]
[assembly: AssemblyFileVersion("0.1.0.2")]
[assembly: AssemblyInformationalVersion(ShadesUp.Release.Version)]

namespace ShadesUp {
    sealed class Setup : Form {
        static readonly Color Background = Color.FromArgb(18, 26, 36);
        static readonly Color Surface = Color.FromArgb(35, 47, 62);
        static readonly Color Mint = Color.FromArgb(104, 235, 192);
        static readonly Color Muted = Color.FromArgb(183, 199, 213);
        static readonly Color Warning = Color.FromArgb(255, 191, 116);
        bool zh;
        readonly Label title, note, location, result, details, credit;
        readonly Button language, browse, apply;
        internal string Selected = "";
        internal string Payload = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "payload", Files.PluginName);
        State? mode;

        internal Setup(bool chinese) {
            zh = chinese;
            Text = "Shades Up  " + Release.Version + "   |   Windows PC";
            ClientSize = new Size(624, 482);
            StartPosition = FormStartPosition.CenterScreen;
            FormBorderStyle = FormBorderStyle.FixedDialog;
            AutoScaleMode = AutoScaleMode.None;
            MaximizeBox = false;
            ShowIcon = false;
            DoubleBuffered = true;
            BackColor = Background;
            ForeColor = Color.White;
            LabelAt(100, 24, 330, 44, 26, FontStyle.Bold, ForeColor).Text = "Shades Up";
            LabelAt(292, 36, 186, 30, 12, FontStyle.Regular, Muted).Text = "by JokerXue";
            LabelAt(31, 78, 540, 25, 10, FontStyle.Bold, Mint).Text =
                "WINDOWS PC ONLY     /     GTA VI     /     STORY MODE";
            language = ButtonAt(486, 30, 106, 34, Surface, ForeColor);
            language.Click += (s,e) => { zh = !zh; RefreshText(); };
            title = LabelAt(31, 124, 562, 33, 14, FontStyle.Bold, ForeColor);
            note = LabelAt(31, 160, 562, 44, 10, FontStyle.Regular, Muted);
            location = LabelAt(32, 216, 416, 44, 10, FontStyle.Regular, ForeColor);
            location.Padding = new Padding(9, 0, 8, 0);
            location.BackColor = Surface;
            location.AutoEllipsis = true;
            browse = ButtonAt(458, 216, 134, 44, Color.FromArgb(57, 77, 97), ForeColor);
            browse.Click += (s,e) => Choose();
            result = LabelAt(31, 276, 562, 30, 11, FontStyle.Bold, Mint);
            details = LabelAt(31, 306, 562, 52, 10, FontStyle.Regular, Muted);
            apply = ButtonAt(32, 377, 560, 47, Mint, Background);
            apply.Click += (s,e) => Confirm();
            credit = LabelAt(31, 437, 562, 28, 9, FontStyle.Regular, Muted);
            credit.TextAlign = ContentAlignment.MiddleCenter;
            RefreshText();
        }

        protected override void OnPaint(PaintEventArgs e) {
            base.OnPaint(e);
            var g = e.Graphics;
            g.SmoothingMode = SmoothingMode.AntiAlias;
            using (var pen = new Pen(Mint, 3)) {
                pen.StartCap = pen.EndCap = LineCap.Round;
                g.DrawLine(pen, 33, 37, 85, 37);
                g.DrawArc(pen, 35, 36, 21, 18, -10, 200);
                g.DrawArc(pen, 62, 36, 21, 18, -10, 200);
                g.DrawArc(pen, 54, 41, 10, 10, 198, 144);
            }
            using (var line = new Pen(Surface)) g.DrawLine(line, 32, 114, 592, 114);
        }

        Label LabelAt(int x,int y,int w,int h,float size, FontStyle style, Color text) {
            var l = new Label { Bounds = new Rectangle(x,y,w,h), AutoSize=false, ForeColor=text,
                UseMnemonic=false, Font=new Font("Segoe UI",size,style), TextAlign=ContentAlignment.MiddleLeft };
            Controls.Add(l);
            return l;
        }
        Button ButtonAt(int x,int y,int w,int h, Color back,Color text) {
            var b = new Button { Bounds=new Rectangle(x,y,w,h), TextAlign=ContentAlignment.MiddleCenter,
                FlatStyle=FlatStyle.Flat, BackColor=back, ForeColor=text, Cursor=Cursors.Hand,
                Font=new Font("Segoe UI",10,FontStyle.Bold), UseVisualStyleBackColor=false };
            b.FlatAppearance.BorderSize=0;
            Controls.Add(b);
            return b;
        }

        string T(string english,string chinese) { return zh ? chinese : english; }
        void Choose() {
            using (var dialog = new OpenFileDialog()) {
                dialog.Title = T("Select the existing Kerosene.asi under mods", "选择 mods 目录中现有的 Kerosene.asi");
                dialog.Filter = "Kerosene.asi|Kerosene.asi";
                dialog.CheckFileExists = true;
                dialog.RestoreDirectory = true;
                dialog.DereferenceLinks = false;
                if (dialog.ShowDialog(this) != DialogResult.OK) return;
                Selected = dialog.FileName;
            }
            RefreshText();
        }
        internal void RefreshText() {
            language.Text = T("简体中文","English");
            title.Text = T("Choose your existing Kerosene.asi", "选择已安装的 Kerosene.asi");
            note.Text = T("Close the game first. Select the file in the mods folder next to vodka.exe.\nSupports Kerosene 0.11.1-alpha (larp) and Shades Up Beta 1 or 2.",
                          "请先退出游戏。在 vodka.exe 所在目录打开 mods 文件夹，选择原有的插件。\n支持 Kerosene 0.11.1-alpha 的 larp 版及 Shades Up Beta 1、2。");
            location.Text = Selected.Length == 0 ? @"…\mods\Kerosene.asi" :
                Selected.Length <= 48 ? Selected : "…" + Selected.Substring(Selected.Length-47);
            browse.Text = T("Browse…", "选择文件…");
            credit.Text = T("Kerosene by ACDevkit and contributors     /     AI coding by Iris (ChatGPT)",
                            "原作  Kerosene · ACDevkit 及贡献者     /     AI 编程协作  Iris（ChatGPT）");
            mode = null;
            if (Selected.Length>0) {
                try { mode = Files.Inspect(Selected, Payload); }
                catch (Exception) { mode = State.Busy; }
            }
            bool ok = mode.HasValue && (Files.Install(mode.Value) || Files.Restore(mode.Value));
            apply.Enabled = ok;
            apply.BackColor = ok ? Mint : Color.FromArgb(148, 165, 179);
            browse.BackColor = ok ? Color.FromArgb(57, 77, 97) : Mint;
            browse.ForeColor = ok ? ForeColor : Background;
            apply.Text = mode.HasValue && Files.Upgrade(mode.Value) ? T("Update Shades Up", "更新 Shades Up")
                       : mode.HasValue && Files.Restore(mode.Value) ? T("Restore original Kerosene", "还原原版 Kerosene")
                                               : T("Back up and install Shades Up", "备份并安装 Shades Up");
            result.ForeColor = ok || !mode.HasValue ? Mint : Warning;
            result.Text = T("Check the selected installation", "请检查所选安装目录");
            switch(mode) {
                case null:
                    result.Text = T("Ready to check your installation", "等待选择插件");
                    details.Text = T("With VISE, setup also adds the Photo Mode helper. Settings and saves stay\nin place. Run this tool again to restore the original plugin.",
                                     "检测到 VISE 时会一并安装拍照模式插件。保留你的设置和存档。\n再次运行此工具并选择同一文件即可还原。");
                    break;
                case State.Stock:
                case State.StockPhoto:
                case State.Upgrade:
                case State.UpgradePhoto:
                    result.Text = Files.Upgrade(mode.Value)
                        ? T("Earlier beta and original backup verified", "已核对旧版 Beta 和原版备份")
                        : T("Original Kerosene and ViceHook verified", "已核对原版 Kerosene 和 ViceHook");
                    details.Text = (Files.WithPhoto(mode.Value)
                        ? T("Setup will install or update plugins\\ShadesUpPhoto.asi.\n", "将安装或更新 plugins\\ShadesUpPhoto.asi。\n")
                        : T("No VISE detected. Glasses controls only, without the Photo Mode fix.\n", "未检测到 VISE。可以推镜，暂不安装拍照修复。\n"))
                        + T("Backup in mods / ", "mods 内的备份文件  ") + Files.BackupName;
                    break;
                case State.Installed:
                case State.InstalledPhoto:
                    result.Text = T("Shades Up is installed", "Shades Up 已安装");
                    details.Text = T("Wear glasses and use Num 5 or F4 → Player → Wardrobe.\n",
                                     "戴好眼镜，使用小键盘 5 或 F4 → 玩家 → 衣柜里的「眼镜上下切换」。\n")
                        + (mode == State.InstalledPhoto
                            ? T("Restore also removes the verified Photo Mode helper.", "还原时也会移除本工具安装并校验过的拍照插件。")
                            : T("The original backup is ready.", "已确认原版备份可用。"));
                    break;
                case State.PhotoConflict:
                    details.Text = T("Check plugins\\ShadesUpPhoto.asi and the receipt in mods.\nSetup will not overwrite a conflict. See docs/Guide.md.",
                                     "请检查 plugins\\ShadesUpPhoto.asi 和 mods 内的安装记录。\n存在冲突时不会覆盖文件，详情见 docs/Guide.zh-CN.md。");
                    break;
                case State.Unknown:
                    details.Text = T("Another version or a custom build is installed. This tool leaves it alone.\nUse a separate, clean Kerosene 0.11.1-alpha installation.",
                                     "检测到其他版本或定制版，已停止。请改用独立的 Kerosene 0.11.1-alpha 原版目录。");
                    break;
                case State.Missing:
                case State.WrongHook:
                    details.Text = T("The original resources or ViceHook could not be verified. Check the official\nKerosene 0.11.1-alpha larp package before trying again.",
                                     "未能验证原版资源或 ViceHook，请检查原版 Kerosene 0.11.1-alpha 的 larp 包。");
                    break;
                case State.BadBackup:
                case State.NoBackup:
                    details.Text = T("The original backup is missing or does not match. No files changed.\nSee docs/Guide.md for manual recovery.",
                                     "原版备份缺失或校验失败，未改动文件。手动恢复请看 docs/Guide.zh-CN.md。");
                    break;
                case State.BadPackage:
                    details.Text = T("The new plugin is missing or damaged. Extract the complete release ZIP\ninto a separate folder before running this tool.",
                                     "新版插件缺失或校验失败。请先把整个发布包解压到单独的文件夹。");
                    break;
                case State.Busy:
                    details.Text = T("Close the game and make sure the selected folder is accessible.\nSelect the file again when ready.",
                                     "请先关闭游戏，确认所选文件夹可以正常读写，再重新选择文件。");
                    break;
                default:
                    details.Text = T("Choose the original file inside mods. Linked files are unsupported.",
                                     "请在 mods 内选择实际的 Kerosene.asi 文件，不支持链接。");
                    break;
            }
        }

        void Confirm() {
            if (!mode.HasValue || !apply.Enabled) return;
            State expected = mode.Value;
            string question = Files.Upgrade(expected) ? T("Update and keep your original backup?", "更新并沿用原版备份？")
                : Files.Install(expected) ? T("Back up and replace this file?", "备份并替换这个文件？")
                : T("Restore the original plugin here?", "将这里的插件还原成原版？");
            if (Files.WithPhoto(expected)) question += Files.Install(expected)
                ? T("\nAlso install or update plugins\\ShadesUpPhoto.asi.", "\n同时安装或更新 plugins\\ShadesUpPhoto.asi。")
                : T("\nAlso remove the verified Photo Mode helper if present.", "\n同时移除本工具安装的拍照插件（如存在）。");
            if (MessageBox.Show(this, question + "\n\n" + Selected, "Shades Up", MessageBoxButtons.YesNo,
                    MessageBoxIcon.Question, MessageBoxDefaultButton.Button2) != DialogResult.Yes) return;
            try {
                Files.Apply(Selected, Payload, expected);
                RefreshText();
                MessageBox.Show(this, Files.Install(expected)
                    ? T("Installed and verified. Wear glasses and press Num 5.\nNo numpad? Open F4 → Player → Wardrobe → Raise or lower glasses.", "安装和校验完成。戴好眼镜，按小键盘 5。\n没有小键盘？打开 F4 → 玩家 → 衣柜 → 眼镜上下切换。")
                    : T("Original restored and verified. Your fits were kept.", "已还原原版并校验，发型微调数据已保留。"), "Shades Up");
            } catch (Exception e) {
                RefreshText();
                MessageBox.Show(this, T("Could not finish. Close the game and check your backup.\n",
                                         "未能完成操作，请关闭游戏并检查备份。\n") + e.Message, "Shades Up",
                                         MessageBoxButtons.OK, MessageBoxIcon.Warning);
            }
        }
        [STAThread]
        static void Main() {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new Setup(CultureInfo.CurrentUICulture.TwoLetterISOLanguageName=="zh"));
        }
    }
}
