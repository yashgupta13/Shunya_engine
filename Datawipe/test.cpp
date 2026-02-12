// #include <QtCore>
// #include <fcntl.h>
// #include <unistd.h>
// #include <sys/stat.h>
// #include <sys/types.h>
// #include <errno.h>

// static const size_t OVERWRITE_BLOCK_BYTES = 1024 * 1024; // 1 MiB
// static const int VERIFY_SAMPLES = 4; // random sample sectors

// //logging process
// enum Level { INFO, WARN, ERROR };
// struct Event { QString ts; QString level; QString message; };
// QList<Event> g_events;

// QString now_ts() { return QDateTime::currentDateTimeUtc().toString(Qt::ISODate); }

// void log_event(Level lvl, const QString &msg) {
//     QString l = (lvl == INFO ? "INFO" : (lvl == WARN ? "WARN" : "ERROR"));
//     g_events.append({ now_ts(), l, msg });
//     if (lvl == INFO) qInfo().noquote() << msg;
//     else if (lvl == WARN) qWarning().noquote() << msg;
//     else qCritical().noquote() << msg;
// }

// //helpers
// QString run_capture(const QString &cmd) {
//     QProcess proc;
//     proc.start("/bin/sh", { "-c", cmd });
//     proc.waitForFinished();
//     return proc.readAllStandardOutput() + proc.readAllStandardError();
// }

// bool file_exists(const QString &p) { return QFileInfo::exists(p); }

// struct DriveInfo {
//     QString devpath;
//     quint64 size_bytes;
//     bool rotational;
//     QString model;
//     QString vendor;
//     QString type; // HDD/SSD/NVMe
// };

// QList<QString> list_block_devices() {
//     QList<QString> devs;
//     QDir dir("/sys/block");
//     for (const QFileInfo &entry : dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot)) {
//         QString name = entry.fileName();
//         if (name.startsWith("sd") || name.startsWith("nvme") || name.startsWith("hd")) {
//             QString devpath = "/dev/" + name;
//             if (file_exists(devpath)) devs.append(devpath);
//         }
//     }
//     std::sort(devs.begin(), devs.end());
//     return devs;
// }

// quint64 get_size_bytes_sysfs(const QString &dev) {
//     QString base = QFileInfo(dev).fileName(); //base name
//     QFile f("/sys/block/" + base + "/size");
//     if (!f.open(QIODevice::ReadOnly)) return 0;
//     bool ok = false;
//     quint64 sectors = QString(f.readAll()).trimmed().toULongLong(&ok);
//     return ok ? sectors * 512ULL : 0; //size bytes
// }

// //hdd ya sdd
// bool is_rotational_sysfs(const QString &dev) {
//     QString base = QFileInfo(dev).fileName();
//     QFile f("/sys/block/" + base + "/queue/rotational");
//     if (!f.open(QIODevice::ReadOnly)) return false;
//     return f.readAll().trimmed() == "1";
// }

// QString read_sysfs_str(const QString &path) {
//     QFile f(path);
//     if (!f.open(QIODevice::ReadOnly)) return "";
//     return QString(f.readAll()).trimmed();
// }

// //main identification
// DriveInfo get_drive_info(const QString &dev) {
//     DriveInfo r;
//     r.devpath = dev;
//     r.size_bytes = get_size_bytes_sysfs(dev);
//     r.rotational = is_rotational_sysfs(dev);
//     QString base = QFileInfo(dev).fileName();
//     r.model = read_sysfs_str("/sys/block/" + base + "/device/model");
//     r.vendor = read_sysfs_str("/sys/block/" + base + "/device/vendor");
//     if (dev.contains("nvme")) r.type = "NVMe";
//     else r.type = (r.rotational ? "HDD" : "SSD");
//     return r;
// }

// //fir hidden sectors
// bool unlock_hpa_dco(const DriveInfo &d) {
//     QString out = run_capture(QString("hdparm -N %1").arg(d.devpath));
//     if (out.contains("max sectors")) {
//         log_event(INFO, "HPA/DCO check: " + out.trimmed());
//         if (out.contains("*")) {
//             log_event(WARN, "Hidden sectors detected, trying unlock...");
//             run_capture(QString("hdparm --yes-i-know-what-i-am-doing --set-max %1").arg(d.devpath));
//         }
//     }
//     return true;
// }

// //hdd erase
// bool overwrite_pass_zero(const DriveInfo &d) {
//     int fd = ::open(d.devpath.toUtf8().constData(), O_WRONLY);
//     if (fd < 0) {
//         log_event(ERROR, "Failed to open device for overwrite: " + d.devpath);
//         return false;
//     }
//     void* buf = nullptr;
//     if (posix_memalign(&buf, 4096, OVERWRITE_BLOCK_BYTES) != 0) {
//         log_event(ERROR, "posix_memalign failed");
//         close(fd);
//         return false;
//     }
//     memset(buf, 0, OVERWRITE_BLOCK_BYTES);
//     quint64 remaining = d.size_bytes;
//     off_t offset = 0;
//     while (remaining) {
//         size_t towrite = (remaining >= OVERWRITE_BLOCK_BYTES) ? OVERWRITE_BLOCK_BYTES : remaining;
//         ssize_t w = pwrite(fd, buf, (ssize_t)towrite, offset);
//         if (w < 0) { log_event(ERROR, "pwrite failed"); break; }
//         remaining -= w; offset += w;
//     }
//     free(buf); fsync(fd); close(fd);
//     log_event(INFO, "Overwrite complete: " + d.devpath);
//     return true;
// }

// //hdparm secure erase
// bool secure_erase_ata(const DriveInfo &d) {
//     log_event(INFO, "Running ATA Secure Erase on " + d.devpath);
//     run_capture(QString("hdparm --user-master u --security-set-pass NULL %1").arg(d.devpath));
//     QString out = run_capture(QString("hdparm --user-master u --security-erase NULL %1").arg(d.devpath));
//     log_event(INFO, out);
//     return !out.contains("failed", Qt::CaseInsensitive);
// }

// bool secure_erase_nvme(const DriveInfo &d) {
//     log_event(INFO, "Running NVMe format/sanitize on " + d.devpath);
//     QString out = run_capture(QString("nvme format %1 --ses=1").arg(d.devpath));
//     log_event(INFO, out);
//     return !out.contains("fail", Qt::CaseInsensitive);
// }

// //randomly reading sectos here to verify
// bool verify_erased(const DriveInfo &d) {
//     log_event(INFO, "Verifying device " + d.devpath);
//     int fd = ::open(d.devpath.toUtf8().constData(), O_RDONLY);
//     if (fd < 0) return false;

//     char buf[512];
//     for (int i=0; i<VERIFY_SAMPLES; i++) {
//         quint64 sector = (QRandomGenerator::global()->generate64() % (d.size_bytes / 512)) * 512;
//         if (pread(fd, buf, 512, sector) < 0) continue;
//         for (int j=0;j<512;j++) if (buf[j] != 0) { close(fd); log_event(WARN, "Non-zero data found"); return false; } //failure
//     }
//     close(fd);
//     log_event(INFO, "Verification passed");
//     return true;
// }

// //report improve if need to
// void export_report_json(const QString &filename, const QList<DriveInfo> &drives, const QString &note) {
//     QJsonObject root;
//     root["generated_at"] = now_ts();
//     root["note"] = note;
//     QJsonArray jdrives;
//     for (const auto &d : drives) {
//         QJsonObject o;
//         o["dev"] = d.devpath;
//         o["size_bytes"] = QString::number(d.size_bytes);
//         o["type"] = d.type;
//         o["model"] = d.model;
//         jdrives.append(o);
//     }
//     root["drives"] = jdrives;
//     QJsonArray jevents;
//     for (const auto &e : g_events) {
//         QJsonObject o;
//         o["ts"] = e.ts;
//         o["level"] = e.level;
//         o["msg"] = e.message;
//         jevents.append(o);
//     }
//     root["events"] = jevents;
//     QJsonDocument doc(root);
//     if (filename.isEmpty()) qInfo().noquote() << doc.toJson();
//     else { QFile f(filename); if (f.open(QIODevice::WriteOnly)) { f.write(doc.toJson()); f.close(); } }
// }


// int main(int argc, char **argv) {
//     QCoreApplication app(argc, argv);

//     bool destructive = false;
//     QString confirmDev, reportFile;
//     QStringList args = app.arguments();
//     for (int i=1; i<args.size(); i++) {
//         if (args[i] == "--confirm" && i+1 < args.size()) { destructive = true; confirmDev = args[++i]; }
//         else if (args[i] == "--report" && i+1 < args.size()) { reportFile = args[++i]; }
//     }

//     auto devs = list_block_devices();
//     log_event(INFO, QString("Found %1 block devices").arg(devs.size()));

//     QList<DriveInfo> drives;
//     for (const auto &d : devs) {
//         DriveInfo di = get_drive_info(d); drives.append(di);
//         log_event(INFO, QString("Device %1 type=%2 size=%3")
//                             .arg(di.devpath)
//                             .arg(di.type)
//                             .arg(QString::number(di.size_bytes)));

//         if (destructive && di.devpath == confirmDev) {
//             unlock_hpa_dco(di);
//             if (di.type == "HDD") overwrite_pass_zero(di);
//             else if (di.type == "SSD") secure_erase_ata(di);
//             else if (di.type == "NVMe") secure_erase_nvme(di);
//             verify_erased(di);
//         }
//     }

//     export_report_json(reportFile, drives, "Final Report");
//     return 0;
// }
