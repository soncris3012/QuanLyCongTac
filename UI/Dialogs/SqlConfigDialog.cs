using System.Drawing;
using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Controls;

namespace QuanLyCongTac.UI.Dialogs;

public partial class SqlConfigDialog : Form
{
    public SqlConfigDialog()
    {
        InitializeComponent();
        DialogUiHelper.StyleDialog(this, "Cấu hình kết nối SQL Server", 520);
        ActionButtonFactory.StyleToolbarButton(btnTest, "info");
        ActionButtonFactory.StyleToolbarButton(btnInitDb, "backup");
        ActionButtonFactory.StyleToolbarButton(btnUseLocal);
        ActionButtonFactory.StyleToolbarButton(btnClose);
        ActionButtonFactory.StyleToolbarButton(btnSave, "check_green");
        btnSave.BackColor = Color.FromArgb(22, 104, 38);
        btnSave.ForeColor = Color.White;
        btnSave.FlatAppearance.BorderColor = Color.FromArgb(18, 86, 30);
        btnSave.FlatAppearance.MouseOverBackColor = Color.FromArgb(28, 128, 48);

        LoadFields();
    }

    private void LoadFields()
    {
        var repo = MockRepository.Instance;
        var cfg = repo.CurrentSqlConfig;
        txtServer.Text = cfg.Server;
        numPort.Value = Math.Clamp(cfg.Port, 1, 65535);
        txtDatabase.Text = cfg.Database;
        txtUser.Text = cfg.User;
        txtPassword.Text = cfg.Password;
        chkAutoConnect.Checked = cfg.AutoConnect;
        SetStatus(repo.SqlStatusMessage, repo.IsSqlConnected ? StatusKind.Ok : StatusKind.Info);
    }

    private SqlConfig CollectConfig() => new()
    {
        Server = txtServer.Text.Trim(),
        Port = (int)numPort.Value,
        Database = txtDatabase.Text.Trim(),
        User = txtUser.Text.Trim(),
        Password = txtPassword.Text,
        TrustServerCertificate = true,
        AutoConnect = chkAutoConnect.Checked
    };

    private enum StatusKind { Info, Ok, Warn, Error }

    private void SetStatus(string text, StatusKind kind)
    {
        lblStatus.Text = text;
        lblStatus.ForeColor = kind switch
        {
            StatusKind.Ok => Color.FromArgb(21, 101, 52),
            StatusKind.Warn => Color.FromArgb(146, 64, 14),
            StatusKind.Error => Color.FromArgb(185, 28, 28),
            _ => Color.FromArgb(71, 85, 105)
        };
    }

    private void SetBusy(bool busy, string? statusText = null)
    {
        UseWaitCursor = busy;
        grpConn.Enabled = !busy;
        btnTest.Enabled = !busy;
        btnInitDb.Enabled = !busy;
        btnSave.Enabled = !busy;
        btnUseLocal.Enabled = !busy;
        btnClose.Enabled = !busy;
        if (statusText != null) SetStatus(statusText, StatusKind.Info);
    }

    private async void OnTestClick(object? sender, EventArgs e)
    {
        var cfg = CollectConfig();
        SetBusy(true, "Đang kiểm tra kết nối tới SQL Server...");
        var check = await Task.Run(() => SqlDatabaseService.TestConnection(cfg));
        SetBusy(false);

        if (!check.ServerReachable)
            SetStatus(check.Message, StatusKind.Error);
        else if (!check.HasDatabase || !check.HasSchema || check.AccountCount == 0)
            SetStatus(check.Message, StatusKind.Warn);
        else
            SetStatus(check.Message, StatusKind.Ok);
    }

    private async void OnInitDbClick(object? sender, EventArgs e)
    {
        var cfg = CollectConfig();
        if (MessageBox.Show(this,
                $"Khởi tạo lại cơ sở dữ liệu '{cfg.Database}' trên {cfg.Server}:{cfg.Port} từ DB_QLYCONGTAC.sql và SeedWorkflow.sql?\n\nLưu ý: Nếu CSDL '{cfg.Database}' đã tồn tại sẽ được tạo mới lại.",
                "Khởi tạo CSDL SQL Server",
                MessageBoxButtons.YesNo,
                MessageBoxIcon.Question) != DialogResult.Yes)
            return;

        SetBusy(true, "Đang tạo CSDL, bảng, trigger, view, stored procedure và nạp dữ liệu mẫu...");
        var initRes = await Task.Run(() => SqlDatabaseService.InitializeDatabase(cfg));
        if (!initRes.Ok)
        {
            SetBusy(false);
            SetStatus(initRes.Message, StatusKind.Error);
            DialogUiHelper.ShowResultError(this, initRes, "Lỗi khởi tạo SQL Server");
            return;
        }

        cfg.Save();
        var connRes = await Task.Run(() => MockRepository.Instance.TryConnectSql(cfg, autoInitIfMissing: false));
        SetBusy(false);

        if (!connRes.Ok)
        {
            SetStatus(connRes.Message, StatusKind.Error);
            DialogUiHelper.ShowResultError(this, connRes);
            return;
        }

        SetStatus(connRes.Message, StatusKind.Ok);
        DialogUiHelper.Info(this, initRes.Message + "\nĐã tự động kết nối và đồng bộ dữ liệu.");
        DialogResult = DialogResult.OK;
        Close();
    }

    private async void OnSaveAndConnectClick(object? sender, EventArgs e)
    {
        var cfg = CollectConfig();
        SetBusy(true, "Đang lưu cấu hình và kết nối SQL Server...");

        var check = await Task.Run(() => SqlDatabaseService.TestConnection(cfg));
        if (!check.ServerReachable)
        {
            SetBusy(false);
            SetStatus(check.Message, StatusKind.Error);
            DialogUiHelper.Warn(this, check.Message, "Không thể kết nối SQL Server");
            return;
        }

        bool autoInit = false;
        if (!check.HasDatabase || !check.HasSchema || check.AccountCount == 0)
        {
            SetBusy(false);
            if (MessageBox.Show(this,
                    $"{check.Message}\n\nBạn có muốn tự động nạp DB_QLYCONGTAC.sql và SeedWorkflow.sql ngay bây giờ?",
                    "Khởi tạo CSDL tự động",
                    MessageBoxButtons.YesNo,
                    MessageBoxIcon.Question) != DialogResult.Yes)
            {
                return;
            }
            autoInit = true;
            SetBusy(true, "Đang khởi tạo lược đồ và dữ liệu mẫu vào SQL Server...");
        }

        cfg.Save();
        var res = await Task.Run(() => MockRepository.Instance.TryConnectSql(cfg, autoInitIfMissing: autoInit));
        SetBusy(false);

        if (!res.Ok)
        {
            SetStatus(res.Message, StatusKind.Error);
            DialogUiHelper.ShowResultError(this, res, "Kết nối SQL Server thất bại");
            return;
        }

        SetStatus(res.Message, StatusKind.Ok);
        DialogResult = DialogResult.OK;
        Close();
    }

    private void OnUseLocalClick(object? sender, EventArgs e)
    {
        var cfg = CollectConfig();
        cfg.AutoConnect = false;
        cfg.Save();
        MockRepository.Instance.DisconnectSql(resetToLocalSeed: true);
        DialogResult = DialogResult.OK;
        Close();
    }
}
