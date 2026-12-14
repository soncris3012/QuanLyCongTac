using QuanLyCongTac.Data;
using QuanLyCongTac.UI.Dialogs;
using QuanLyCongTac.UI.Forms;

namespace QuanLyCongTac;

internal static class Program
{
    [STAThread]
    private static void Main()
    {
        AppContext.SetSwitch("Switch.Microsoft.Data.SqlClient.UseManagedNetworkingOnWindows", true);

        Application.SetHighDpiMode(HighDpiMode.PerMonitorV2);
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);

        var repo = MockRepository.Instance;
        if (repo.CurrentSqlConfig.AutoConnect)
        {
            var check = SqlDatabaseService.TestConnection(repo.CurrentSqlConfig);
            if (check.ServerReachable)
                repo.TryConnectSql(autoInitIfMissing: true);
        }

        using var login = new LoginDialog();
        if (login.ShowDialog() != DialogResult.OK)
            return;

        Application.Run(new MainForm());
    }
}
