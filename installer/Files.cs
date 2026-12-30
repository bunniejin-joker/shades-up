// Shades Up for Windows PCs. Verified Kerosene replacement with an optional VISE helper.
// Copyright (c) 2026 JokerXue. MIT. See CREDITS.md for all contributors.
using System;
using System.IO;
using System.Security.Cryptography;
using System.Diagnostics;

namespace ShadesUp {
    internal enum State { Stock, StockPhoto, Upgrade, UpgradePhoto, Installed, InstalledPhoto, PhotoConflict, Unknown, Missing, WrongHook, BadBackup, NoBackup, BadPackage, Busy, Unsafe }

    internal static class Files {
        internal const string StockHash = "82d0867d6cdcd1159420a314413d791ef3d80d7fd8646936187b7720dddf3c96";
        internal const string HookHash = "4fa021162840195c2d236ed8d4b51ef4c15ebc7535c9cc59bfa8d952b17e207d";
        internal const string BackupName = "Kerosene.asi.shadesup-original.bak";
        internal const string PluginName = "Kerosene.asi";

        // Accept only known public builds with a verified upstream backup.
        const string EarlyHash = "7ef87f7a31dc786acea058421b5dff2befa19eca7443345e3e2922ffd41099d7";
        internal const string Beta1Hash = "c579c0968aa5b15601d48b06f06d6528cf9c13f141ff2d117830c49478643de7";
        internal const string Beta1PhotoHash = "8ea1daa0da96b27de7640e85b7239051c900319698ea092d428ce349076d7379";
        internal const string Beta2Hash = "b57dcec2c9bfac62d08545b78deef384ffe81e23ae38592cd98c034d00c891c8";
        internal const string Beta2PhotoHash = "5bf2be41bf75985a6f6e1b53454effa47c3c03616a0a00cbcb98cc2e8a8f2805";
        internal const string Beta3Hash = "e9027849791f651e7a27b96c4892d696fb9dcc6e5b8750b00759afb7e57b5c72";
        internal const string Beta3PhotoHash = "a93cff5197120fe91ac541c6e102025d0239f59bce4bbcd5e0cc4ceb11c1cf96";
        internal const string Beta4Hash = "42bb66a5fbf1c63a6e6d3bd997e73ea3ebc317b331b194ce892021bd0c4e0a34";
        internal const string Beta4PhotoHash = "c571132eacc10f5964ec980854f3380c161c12d635a5bdf08aec4619e1fd0f0f";
        // Darner uses VISE Runner 1.1.0 in native, one directory above plugins.
        const string RunnerHook = "20e3d4a7dec9e66d290cbb03af425465450254021fc3425b027c4b70fdf9aba2";
        const string RunnerCore = "f4a7cef12fe1a80e9cb891ea060601c2d2c4e4107c10557b3222b7dc42fcf3bc";
        const string RunnerProxy = "1468947b34a42fd3cc6faffa6bb70bbd2c3ade378710e23cc8c4cfed31864873";
        // Match the managed helper to the exact plugin being replaced. The earliest
        // Beta 1 build had no helper. Never take ownership of a manual installation.
        static string OldPhotoHash(string plugin) {
            if (plugin == Beta1Hash) return Beta1PhotoHash;
            if (plugin == Beta2Hash) return Beta2PhotoHash;
            if (plugin == Beta3Hash) return Beta3PhotoHash;
            if (plugin == Beta4Hash) return Beta4PhotoHash;
            return null;
        }
        internal const string PhotoName = "ShadesUpPhoto.asi";
        internal static string Receipt(string target) { return target + ".shadesup-photo.sha256"; }
        internal static bool WithPhoto(State state) {
            return state == State.StockPhoto || state == State.UpgradePhoto || state == State.InstalledPhoto;
        }
        internal static bool Upgrade(State state) {
            return state == State.Upgrade || state == State.UpgradePhoto;
        }
        internal static bool Install(State state) {
            return state == State.Stock || state == State.StockPhoto || Upgrade(state);
        }
        internal static bool Restore(State state) {
            return state == State.Installed || state == State.InstalledPhoto;
        }

        static bool Present(string path) {
            try { File.GetAttributes(path); return true; }
            catch (FileNotFoundException) { return false; }
            catch (DirectoryNotFoundException) { return false; }
        }
        static bool Matches(string path, string digest) {
            return File.Exists(path) && !Link(path) && Digest(path) == digest;
        }
        static string PhotoPayload(string payload) {
            return Path.Combine(Path.GetDirectoryName(payload), PhotoName);
        }
        static string Host(string target) {
            return Directory.GetParent(Path.GetDirectoryName(target)).FullName;
        }
        static string Plugins(string target) { return Path.Combine(Host(target), "plugins"); }
        static string Photo(string target) { return Path.Combine(Plugins(target), PhotoName); }
        static bool UnsafeFolder(string path) {
            return Present(path) && (!Directory.Exists(path) || Link(path));
        }
        static bool OwnReceipt(string path, string expected = Release.PhotoHash) {
            return File.Exists(path) && !Link(path) && new FileInfo(path).Length == expected.Length &&
                File.ReadAllText(path) == expected;
        }

        internal static string Digest(string path) {
            using (SHA256 sha = SHA256.Create())
            using (var stream = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read))
                return BitConverter.ToString(sha.ComputeHash(stream)).Replace("-", "").ToLowerInvariant();
        }

        static bool Link(string path) {
            return (File.GetAttributes(path) & FileAttributes.ReparsePoint) != 0;
        }

        internal static string Backup(string target) {
            return Path.Combine(Path.GetDirectoryName(target), BackupName);
        }

        static bool Running(string mods) {
            var host = Directory.GetParent(mods);
            if (host == null) return true;
            foreach (var name in new[] { "darner", "darner-native", "vodka", "larp", "game_scarlett_master" }) {
                foreach (var process in Process.GetProcessesByName(name)) {
                    using (process) {
                        try {
                            var folder = Path.GetDirectoryName(process.MainModule.FileName);
                            if ((host.Parent != null && String.Equals(host.Name, "native", StringComparison.OrdinalIgnoreCase)
                                    && String.Equals(folder, host.Parent.FullName, StringComparison.OrdinalIgnoreCase)) ||
                                String.Equals(folder, host.FullName, StringComparison.OrdinalIgnoreCase) ||
                                String.Equals(folder, Path.Combine(host.FullName, "bin"), StringComparison.OrdinalIgnoreCase))
                                return true;
                        } catch (InvalidOperationException) { }
                          catch (System.ComponentModel.Win32Exception) { return true; }
                    }
                }
            }
            return false;
        }

        internal static State Inspect(string target, string payload) {
            if (String.IsNullOrEmpty(target) || !File.Exists(target)) return State.Missing;
            target = Path.GetFullPath(target);
            var mods = Path.GetDirectoryName(target);
            var host = Directory.GetParent(mods);
            if (host == null) return State.Unsafe;
            bool native = String.Equals(Path.GetFileName(mods), "plugins", StringComparison.OrdinalIgnoreCase)
                && String.Equals(host.Name, "native", StringComparison.OrdinalIgnoreCase);
            if (!String.Equals(Path.GetFileName(target), PluginName, StringComparison.OrdinalIgnoreCase) ||
                (!native && !String.Equals(Path.GetFileName(mods), "mods", StringComparison.OrdinalIgnoreCase)) ||
                Link(target) || Link(mods)) return State.Unsafe;
            if (Running(mods)) return State.Busy;
            var backup = Backup(target);
            var hash = Digest(target);
            string oldPhotoHash = OldPhotoHash(hash);
            bool updating = hash == EarlyHash || oldPhotoHash != null;
            if (hash != Release.PluginHash && hash != StockHash && !updating) return State.Unknown;
            if (Link(Host(target))) return State.Unsafe;
            if (Directory.Exists(backup) || (File.Exists(backup) && (Link(backup) || Digest(backup) != StockHash)))
                return State.BadBackup;
            if (hash != StockHash && !File.Exists(backup)) return State.NoBackup;
            // Restore without depending on the loader or the distribution files.
            // A receipt distinguishes our helper from a manually installed one.
            string receipt = Receipt(target);
            if (hash == Release.PluginHash) {
                if (!Present(receipt)) return State.Installed;
                if (!OwnReceipt(receipt) || UnsafeFolder(Plugins(target))) return State.PhotoConflict;
                if (Present(Photo(target)) && !Matches(Photo(target), Release.PhotoHash)) return State.PhotoConflict;
                return State.InstalledPhoto;
            }
            bool managed = Present(receipt);
            if (managed && (oldPhotoHash == null || !OwnReceipt(receipt, oldPhotoHash) ||
                UnsafeFolder(Plugins(target)) || (Present(Photo(target)) && !Matches(Photo(target), oldPhotoHash))))
                return State.PhotoConflict;
            var hook = Path.Combine(mods, "ViceHook.dll");
            var data = Path.Combine(mods, "Kerosene");
            if (!Directory.Exists(data) || Link(data) || !File.Exists(Path.Combine(data, "banner.png")) ||
                !File.Exists(Path.Combine(data, "locations.txt"))) return State.Missing;
            if (native) {
                if (Present(hook) || Present(Path.Combine(host.FullName, "mods", PluginName)) ||
                    Present(Path.Combine(host.FullName, PluginName))) return State.Unsafe;
                if (!Matches(Path.Combine(host.FullName, "ViceHook.dll"), RunnerHook) ||
                    !Matches(Path.Combine(host.FullName, "vise_core.dll"), RunnerCore) ||
                    !Matches(Path.Combine(host.FullName, "xinput1_4.dll"), RunnerProxy))
                    return State.WrongHook;
            } else if (!Matches(hook, HookHash)) return State.WrongHook;
            if (!File.Exists(payload) || Link(payload) || Digest(payload) != Release.PluginHash)
                return State.BadPackage;
            string core = Path.Combine(Host(target), "vise_core.dll");
            if (!Present(core)) {
                // A previously managed helper may outlive its host. Upgrade it
                // with the main plugin, without dropping its restore receipt.
                if (!managed) return updating ? State.Upgrade : State.Stock;
                if (!Present(Photo(target))) return State.PhotoConflict;
            } else if (!File.Exists(core) || Link(core)) return State.Unsafe;
            if (UnsafeFolder(Plugins(target)) || (!managed && Present(Photo(target)))) return State.PhotoConflict;
            if (!Matches(PhotoPayload(payload), Release.PhotoHash)) return State.BadPackage;
            return updating ? State.UpgradePhoto : State.StockPhoto;
        }

        internal static void Apply(string target, string payload, State expected) {
            bool install = Install(expected), photo = WithPhoto(expected);
            if (!install && !Restore(expected)) throw new InvalidOperationException("No valid action.");
            target = Path.GetFullPath(target);
            if (Inspect(target, payload) != expected)
                throw new InvalidOperationException("Selection changed. Please check the file again.");
            var original = Backup(target);
            var incoming = install ? payload : original;
            var wanted = install ? Release.PluginHash : StockHash;
            var before = Digest(target);
            string oldPhotoHash = OldPhotoHash(before);
            if (Upgrade(expected) ? (before != EarlyHash && oldPhotoHash == null) :
                before != (install ? StockHash : Release.PluginHash))
                throw new IOException("Plugin changed after selection.");
            string temp = Path.Combine(Path.GetDirectoryName(target), ".shadesup-" + Guid.NewGuid().ToString("N"));
            string previous = temp + ".previous", staged = temp + ".tmp";
            string helper = Photo(target), receipt = Receipt(target);
            string tempHelper = temp + ".photo", tempReceipt = temp + ".receipt";
            string oldHelper = temp + ".oldphoto", oldReceipt = temp + ".oldreceipt";
            bool swappedHelper = false, swappedReceipt = false;
            bool switched = false, movedHelper = false, movedReceipt = false, done = false;
            try {
                File.Copy(incoming, staged, false);
                if (Digest(staged) != wanted) throw new IOException("Staging check failed.");
                if (install && photo) {
                    File.Copy(PhotoPayload(payload), tempHelper, false);
                    using (var stream = File.Open(tempReceipt, FileMode.CreateNew, FileAccess.Write))
                    using (var writer = new StreamWriter(stream, System.Text.Encoding.ASCII)) writer.Write(Release.PhotoHash);
                    if (!Matches(tempHelper, Release.PhotoHash) || !OwnReceipt(tempReceipt))
                        throw new IOException("Photo staging check failed.");
                }
                if (before == StockHash && !File.Exists(original)) File.Copy(target, original, false);
                if (Inspect(target, payload) != expected || !Matches(original, StockHash))
                    throw new IOException("Files changed during setup.");
                using (var check = new FileStream(target, FileMode.Open, FileAccess.Read, FileShare.None)) { }
                // Move without overwriting. Keep both originals until verification succeeds.
                if (photo && install) {
                    Directory.CreateDirectory(Plugins(target));
                    if (UnsafeFolder(Plugins(target))) throw new IOException("Invalid plugins folder.");
                    if (expected == State.UpgradePhoto && oldPhotoHash != null && Present(receipt)) {
                        File.Move(receipt, oldReceipt);
                        swappedReceipt = true;
                        if (!OwnReceipt(oldReceipt, oldPhotoHash)) throw new IOException("Previous receipt changed.");
                        if (Present(helper)) {
                            File.Move(helper, oldHelper);
                            swappedHelper = true;
                            if (!Matches(oldHelper, oldPhotoHash)) throw new IOException("Previous helper changed.");
                        }
                    }
                    File.Move(tempHelper, helper);
                    movedHelper = true;
                    File.Move(tempReceipt, receipt);
                    movedReceipt = true;
                } else if (photo) {
                    File.Move(receipt, tempReceipt);
                    movedReceipt = true;
                    if (!OwnReceipt(tempReceipt)) throw new IOException("Photo receipt changed.");
                    if (Present(helper)) {
                        File.Move(helper, tempHelper);
                        movedHelper = true;
                        if (!Matches(tempHelper, Release.PhotoHash)) throw new IOException("Photo helper changed.");
                    }
                }
                File.Replace(staged, target, previous);
                switched = true;
                if (!Matches(target, wanted) || !Matches(previous, before) || !Matches(original, StockHash) ||
                    (photo && install && (!Matches(helper, Release.PhotoHash) || !OwnReceipt(receipt))) ||
                    (photo && !install && (Present(helper) || Present(receipt))))
                    throw new IOException("Verification failed.");
                done = true;
            } finally {
                if (!done) {
                    if (switched) File.Replace(previous, target, null);
                    if (movedHelper) File.Move(install ? helper : tempHelper, install ? tempHelper : helper);
                    if (movedReceipt) File.Move(install ? receipt : tempReceipt, install ? tempReceipt : receipt);
                    if (swappedHelper) File.Move(oldHelper, helper);
                    if (swappedReceipt) File.Move(oldReceipt, receipt);
                } else {
                    File.Delete(previous);
                    if (swappedHelper) File.Delete(oldHelper);
                    if (swappedReceipt) File.Delete(oldReceipt);
                }
                if (File.Exists(staged)) File.Delete(staged);
                if (File.Exists(tempHelper)) File.Delete(tempHelper);
                if (File.Exists(tempReceipt)) File.Delete(tempReceipt);
            }
        }
    }
}
