using System.Text.Json;
using Microsoft.Data.SqlClient;

namespace QuanLyCongTac.Data;

public sealed class SqlConfig
{
    public string Server { get; set; } = "127.0.0.1";
    public int Port { get; set; } = 1433;
    public string Database { get; set; } = "QLKeHoachCongTac";
    public string User { get; set; } = "sa";
    public string Password { get; set; } = string.Empty;
    public bool TrustServerCertificate { get; set; } = true;
    public bool AutoConnect { get; set; } = true;

    private static readonly JsonSerializerOptions JsonOpts = new() { WriteIndented = true };

    public static string DefaultConfigPath
    {
        get
        {
            string localAppData = Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
            if (!string.IsNullOrWhiteSpace(localAppData))
                return Path.Combine(localAppData, "QuanLyCongTac", "sqlconfig.json");
            return Path.Combine(AppContext.BaseDirectory, "sqlconfig.json");
        }
    }

    public static SqlConfig Load()
    {
        var cfg = new SqlConfig();

        string[] candidates =
        [
            DefaultConfigPath,
            Path.Combine(AppContext.BaseDirectory, "sqlconfig.json")
        ];

        foreach (string path in candidates)
        {
            if (!File.Exists(path)) continue;
            try
            {
                string json = File.ReadAllText(path);
                var loaded = JsonSerializer.Deserialize<SqlConfig>(json);
                if (loaded != null)
                {
                    cfg = loaded;
                    break;
                }
            }
            catch
            {
                // Keep defaults when local config file is malformed
            }
        }

        ApplyEnvOverride("MSSQL_HOST", v => cfg.Server = v);
        ApplyEnvOverride("SQL_SERVER", v => cfg.Server = v);
        ApplyEnvOverride("MSSQL_PORT", v => { if (int.TryParse(v, out int p) && p > 0) cfg.Port = p; });
        ApplyEnvOverride("SQL_PORT", v => { if (int.TryParse(v, out int p) && p > 0) cfg.Port = p; });
        ApplyEnvOverride("MSSQL_DATABASE", v => cfg.Database = v);
        ApplyEnvOverride("SQL_DATABASE", v => cfg.Database = v);
        ApplyEnvOverride("MSSQL_USER", v => cfg.User = v);
        ApplyEnvOverride("SQL_USER", v => cfg.User = v);
        ApplyEnvOverride("MSSQL_SA_PASSWORD", v => cfg.Password = v);
        ApplyEnvOverride("MSSQL_PASSWORD", v => cfg.Password = v);
        ApplyEnvOverride("SQL_PASSWORD", v => cfg.Password = v);

        return cfg;
    }

    private static void ApplyEnvOverride(string key, Action<string> setter)
    {
        string? val = Environment.GetEnvironmentVariable(key);
        if (!string.IsNullOrWhiteSpace(val))
            setter(val.Trim());
    }

    public void Save()
    {
        string path = DefaultConfigPath;
        string? dir = Path.GetDirectoryName(path);
        if (!string.IsNullOrEmpty(dir))
            Directory.CreateDirectory(dir);
        File.WriteAllText(path, JsonSerializer.Serialize(this, JsonOpts));
    }

    public SqlConfig Clone() => new()
    {
        Server = Server,
        Port = Port,
        Database = Database,
        User = User,
        Password = Password,
        TrustServerCertificate = TrustServerCertificate,
        AutoConnect = AutoConnect
    };

    public string BuildConnectionString(bool master = false, bool pooling = true, int connectTimeoutSeconds = 5)
    {
        string cleanServer = string.IsNullOrWhiteSpace(Server) ? "127.0.0.1" : Server.Trim();
        string dataSource = Port > 0 && !cleanServer.Contains(',') ? $"{cleanServer},{Port}" : cleanServer;
        var builder = new SqlConnectionStringBuilder
        {
            DataSource = dataSource,
            InitialCatalog = master ? "master" : (string.IsNullOrWhiteSpace(Database) ? "QLKeHoachCongTac" : Database.Trim()),
            UserID = string.IsNullOrWhiteSpace(User) ? "sa" : User.Trim(),
            Password = Password ?? string.Empty,
            TrustServerCertificate = TrustServerCertificate,
            Encrypt = SqlConnectionEncryptOption.Optional,
            ConnectTimeout = connectTimeoutSeconds,
            Pooling = pooling,
            MultipleActiveResultSets = false
        };
        return builder.ConnectionString;
    }

    public string DisplayEndpoint => $"{Server}:{Port}/{Database}";
}
