using QuanLyCongTac.UI.Dialogs;
using QuanLyCongTac.UI.Forms;

namespace QuanLyCongTac;

internal static class Program
{
    [STAThread]
    private static void Main()
    {
        Application.SetHighDpiMode(HighDpiMode.PerMonitorV2);
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);

        using var login = new LoginDialog();
        if (login.ShowDialog() != DialogResult.OK)
            return;

        Application.Run(new MainForm());
    }
}
