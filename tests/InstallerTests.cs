using System;
using System.IO;
using System.Drawing;
using System.Drawing.Imaging;
using System.Windows.Forms;

namespace ShadesUp {
    // All tests use a newly created fixture extracted from the official larp release.
    static class InstallerTests {
        static int passed;
        static void Check(bool ok, string description) {
            if (!ok) throw new InvalidOperationException(description);
            Console.WriteLine("PASS " + description);
            passed++;
        }
        static void Reject(string target, string payload, State want, State action, string description) {
            var digest = Files.Digest(target);
            bool rejected = false;
            try { Files.Apply(target, payload, action); }
            catch (InvalidOperationException) { rejected = true; }
            Check(rejected && Files.Inspect(target, payload)==want && digest==Files.Digest(target), description);
        }
        static void Preview(string dir, string target, string payload, string file, bool zh) {
            using (var pane = new Setup(zh)) {
                pane.Selected = target;
                pane.Payload = payload;
                pane.RefreshText();
                using (var bitmap = new Bitmap(pane.ClientSize.Width, pane.ClientSize.Height)) {
                    pane.FormBorderStyle = FormBorderStyle.None;
                    pane.ClientSize = bitmap.Size;
                    pane.DrawToBitmap(bitmap, pane.ClientRectangle);
                    foreach (Control c in pane.Controls) c.DrawToBitmap(bitmap, c.Bounds);
                    bitmap.Save(Path.Combine(dir, file + ".png"), ImageFormat.Png);
                }
            }
        }
        [STAThread]
        static void Main() {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            string root = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "fixture");
            if (!File.Exists(Path.Combine(root,".test-only"))) throw new InvalidOperationException("Missing local fixture.");
            string mods = Path.Combine(root,"中文 test (PC)","mods");
            string target = Path.Combine(mods, Files.PluginName);
            string stock = Files.Digest(target);
            string payload = Path.Combine(root,"payload", Files.PluginName);
            string plugin = Files.Digest(payload);
            string original = Files.Backup(target);
            string fake = Path.Combine(root,"Kerosene.asi");
            string hook = Path.Combine(mods,"ViceHook.dll");
            string data = Path.Combine(mods,"Kerosene");
            string config = Path.Combine(data,"settings.ini");
            File.WriteAllText(config, "original fixture settings");
            var settings = Files.Digest(config);
            Check(Files.Inspect(target,payload)==State.Stock && stock==Files.StockHash,"stock plugin and loader, spaces and Unicode");
            Preview(root, "", payload, "home",false);
            Preview(root, "", payload, "home-cn",true);
            Preview(root, target, payload, "stock",true);
            File.Copy(target, fake);
            Reject(fake, payload, State.Unsafe, State.Stock, "wrong directory");
            Reject(target, fake, State.BadPackage, State.Stock, "wrong payload digest");
            Reject(target, fake+".missing", State.BadPackage, State.Stock,"missing payload");
            string before = Files.Digest(hook);
            File.Move(hook, hook+".pending");
            Reject(target,payload,State.WrongHook,State.Stock,"missing loader");
            File.WriteAllText(hook, "other loader");
            Reject(target,payload,State.WrongHook,State.Stock,"different loader");
            File.Copy(hook+".pending", hook, true);
            File.Move(Path.Combine(data,"locations.txt"),Path.Combine(data,"locations.tmp"));
            Reject(target,payload,State.Missing,State.Stock,"missing resources");
            File.Move(Path.Combine(data,"locations.tmp"),Path.Combine(data,"locations.txt"));
            File.WriteAllText(target,"a different custom configuration");
            Reject(target,payload,State.Unknown,State.Stock,"custom build preserved");
            File.Copy(fake, target, true);
            File.WriteAllText(original,"preserve existing user backup");
            var conflict = Files.Digest(original);
            Reject(target,payload,State.BadBackup,State.Stock,"unrecognized backup");
            Check(conflict==Files.Digest(original),"other backup preserved");
            File.Move(original,original+".unrelated");
            using (var l = File.Open(target, FileMode.Open, FileAccess.Read, FileShare.Read)) {
                bool blocked = false;
                try { Files.Apply(target,payload,State.Stock); } catch (IOException) { blocked=true; }
                Check(blocked && Files.Digest(target)==stock,"locked plugin left intact");
            }
            if (File.Exists(original)) File.Move(original,original+".previous");
            Files.Apply(target,payload,State.Stock);
            Check(Files.Inspect(target,payload)==State.Installed && Files.Digest(target)==plugin &&
                Files.Digest(original)==stock, "first install with verified backup");
            Preview(root,target,payload,"installed",false);
            Reject(target,payload,State.Installed,State.Stock,"stale repeat install");
            File.Move(original,original+".missing");
            Reject(target,payload,State.NoBackup,State.Installed,"missing backup on restore");
            File.Copy(payload,original);
            Reject(target,payload,State.BadBackup,State.Installed,"corrupt backup on restore");
            File.Copy(original+".missing",original,true);
            File.WriteAllText(target,"modified after install");
            Reject(target,payload,State.Unknown,State.Installed,"customized after install");
            File.Copy(payload,target,true);
            Files.Apply(target, payload+".missing", State.Installed);
            Check(Files.Digest(target)==stock && Files.Digest(original)==stock,"byte-exact restore even without payload");
            Reject(target,payload,State.Stock,State.Installed,"stale repeat restore");
            var time = File.GetLastWriteTimeUtc(original);
            Files.Apply(target,payload,State.Stock);
            Check(time==File.GetLastWriteTimeUtc(original) && Files.Digest(target)==plugin,"verified backup reused");
            Files.Apply(target,payload,State.Installed);
            Check(Files.Digest(target)==stock && Files.Digest(config)==settings &&
                  Files.Digest(hook)==before && Files.Digest(original+".unrelated")==conflict,"round trip preserves other files");
            Check(Directory.GetFiles(mods,".shadesup-*").Length==0 &&
                  Directory.GetFiles(mods,"*.asi").Length==1,"no temporary plugin or second ASI");
            string host = Directory.GetParent(mods).FullName;
            string dir = Path.Combine(host,"plugins");
            string photo = Path.Combine(dir,Files.PhotoName);
            string receipt = Files.Receipt(target);
            string extra = Path.Combine(Path.GetDirectoryName(payload),Files.PhotoName);
            string core = Path.Combine(host,"vise_core.dll");
            Check(!Directory.Exists(dir) && !File.Exists(receipt),"base install needs no VISE folder");
            File.WriteAllText(core,"mock host marker");
            Reject(target,payload,State.StockPhoto,State.Stock,"loader appeared after selection");
            File.Move(extra,extra+".real");
            Reject(target,payload,State.BadPackage,State.StockPhoto,"missing photo payload");
            File.WriteAllText(extra,"other photo file");
            Reject(target,payload,State.BadPackage,State.StockPhoto,"damaged photo payload");
            File.Copy(extra+".real",extra,true);
            File.WriteAllText(dir,"folder conflict");
            Reject(target,payload,State.PhotoConflict,State.StockPhoto,"plugins path blocked by file");
            File.Move(dir,dir+".unrelated");
            Files.Apply(target,payload,State.StockPhoto);
            Check(Files.Inspect(target,payload)==State.InstalledPhoto && Files.Digest(photo)==Release.PhotoHash &&
                File.ReadAllText(receipt)==Release.PhotoHash && Files.Digest(target)==plugin,"install including photo helper");
            var neighbor=Path.Combine(dir,"Other.asi");
            File.WriteAllText(neighbor,"existing plugin");
            var keep=Files.Digest(neighbor);
            File.WriteAllText(receipt,"not a receipt");
            Reject(target,payload,State.PhotoConflict,State.InstalledPhoto,"unknown receipt preserved");
            File.WriteAllText(receipt,Release.PhotoHash);
            File.WriteAllText(photo,"custom photo helper");
            Reject(target,payload,State.PhotoConflict,State.InstalledPhoto,"customized helper preserved");
            File.Copy(extra,photo,true);
            using (var locked=File.Open(photo,FileMode.Open,FileAccess.Read,FileShare.Read)) {
                bool stopped=false;
                try { Files.Apply(target,payload,State.InstalledPhoto); } catch (IOException) { stopped=true; }
                Check(stopped && Files.Digest(target)==plugin && Files.Inspect(target,payload)==State.InstalledPhoto,
                    "locked helper restores receipt and leaves both files intact");
            }
            File.Move(core,core+".absent");
            Files.Apply(target,payload+".absent",State.InstalledPhoto);
            Check(!File.Exists(photo) && !File.Exists(receipt) && Files.Digest(target)==stock &&
                Files.Digest(neighbor)==keep,"restore without loader or payload, preserve neighboring plugin");
            File.Move(core+".absent",core);
            File.Copy(extra,photo);
            Reject(target,payload,State.PhotoConflict,State.StockPhoto,"never claim a manual installation");
            File.Move(photo,photo+".manual");
            Files.Apply(target,payload,State.StockPhoto);
            File.Move(photo,photo+".absent");
            Files.Apply(target,payload,State.InstalledPhoto);
            Check(!File.Exists(receipt) && Files.Digest(target)==stock && Files.Digest(original)==stock &&
                Files.Digest(config)==settings && Files.Digest(neighbor)==keep &&
                Directory.GetFiles(mods,".shadesup-*").Length==0, "missing helper does not block safe restore");
            File.Move(core,core+".absent");
            Files.Apply(target,payload,State.Stock);
            File.Move(photo+".manual",photo);
            Files.Apply(target,payload,State.Installed);
            Check(Files.Digest(photo)==Release.PhotoHash && Files.Digest(target)==stock &&
                Files.Digest(config)==settings,"base restore leaves manually added helper intact");
            Console.WriteLine(passed + " installer checks passed");
        }
    }
}
