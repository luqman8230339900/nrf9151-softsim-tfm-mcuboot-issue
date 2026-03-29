/*
 * certificates.h
 * Proxigen IoT Fleet - X.509 Certificates
 * 
 * Valid for 10 years (until January 2036)
 * Same certificate for ALL Proxigen devices
 * 
 * Server: coaps://18.208.250.9:5684
 */

#ifndef CERTIFICATES_H_
#define CERTIFICATES_H_

/* Proxigen Root CA Certificate
 * Issuer: Proxigen IoT Root CA
 * Valid: 2026-01-17 to 2036-01-15
 * Used to verify the LWM2M server certificate
 */
static const char server_ca_cert[] =
"-----BEGIN CERTIFICATE-----\n"
"MIIB0zCCAXmgAwIBAgIUOo6svGscWMuBlpjwbN9X77mnGx8wCgYIKoZIzj0EAwIw\n"
"PzELMAkGA1UEBhMCREUxETAPBgNVBAoMCFByb3hpZ2VuMR0wGwYDVQQDDBRQcm94\n"
"aWdlbiBJb1QgUm9vdCBDQTAeFw0yNjAxMTcxNDEwMzhaFw0zNjAxMTUxNDEwMzha\n"
"MD8xCzAJBgNVBAYTAkRFMREwDwYDVQQKDAhQcm94aWdlbjEdMBsGA1UEAwwUUHJv\n"
"eGlnZW4gSW9UIFJvb3QgQ0EwWTATBgcqhkjOPQIBBggqhkjOPQMBBwNCAASaBaEH\n"
"P/RZ4epwXiTVChKRaaKISNHvmDQWKwbw3/p+7OHXaxl7CivajSf1c8LdX9/6j9hk\n"
"oGis+fdmcZRHoixUo1MwUTAdBgNVHQ4EFgQUZbjvc8One1L2IQmwnyoP0QlVlygw\n"
"HwYDVR0jBBgwFoAUZbjvc8One1L2IQmwnyoP0QlVlygwDwYDVR0TAQH/BAUwAwEB\n"
"/zAKBggqhkjOPQQDAgNIADBFAiBEdaNoHriDS2X7bZean5OrfNkhR3Y8BUN6JYtq\n"
"UXGsWwIhAJBjwDcpwt/HR6Lnd6L8bapLfo1m0yRJFoc3SSWIiZ+7\n"
"-----END CERTIFICATE-----\n";

/* Proxigen Fleet Client Certificate
 * Subject: Proxigen IoT Fleet / Proxigen / IoT Devices / DE
 * Signed by: Proxigen IoT Root CA
 * Valid: 2026-01-17 to 2036-01-15
 * 
 * This certificate is SHARED by all Proxigen devices.
 * Each device is identified by its unique endpoint name (IMEI).
 */
static const char client_cert[] =
"-----BEGIN CERTIFICATE-----\n"
"MIIBjDCCATMCFDTlueJ2VPUNPeRjgvCbp6oSU3LxMAoGCCqGSM49BAMCMD8xCzAJ\n"
"BgNVBAYTAkRFMREwDwYDVQQKDAhQcm94aWdlbjEdMBsGA1UEAwwUUHJveGlnZW4g\n"
"SW9UIFJvb3QgQ0EwHhcNMjYwMTE3MTQxNjI0WhcNMzYwMTE1MTQxNjI0WjBTMQsw\n"
"CQYDVQQGEwJERTERMA8GA1UECgwIUHJveGlnZW4xFDASBgNVBAsMC0lvVCBEZXZp\n"
"Y2VzMRswGQYDVQQDDBJQcm94aWdlbiBJb1QgRmxlZXQwWTATBgcqhkjOPQIBBggq\n"
"hkjOPQMBBwNCAATfHDJR5V6vzrpdWhSI6o2MLbX6ha99bYPhRvSdGRr+iOeB8Z72\n"
"rDeMWsTfVMyeoo5z4eZYUHjcDABs1Lvy29rHMAoGCCqGSM49BAMCA0cAMEQCIA3G\n"
"uyGjewXDS7w7R4MlUN0PSMqNa7RPdQ8i44Xvpu/hAiAvCN0+i9CcM21ugoy3VqSt\n"
"od78eZJor06pC0wSRhbKAw==\n"
"-----END CERTIFICATE-----\n";

/* Proxigen Fleet Client Private Key
 * KEEP THIS SECURE - Same key used by all fleet devices
 */
static const char client_key[] =
"-----BEGIN EC PRIVATE KEY-----\n"
"MHcCAQEEIJN6XaR/y9siNCZdUvg/8jVU9AMXbGekx2RlgVPwDB+PoAoGCCqGSM49\n"
"AwEHoUQDQgAE3xwyUeVer866XVoUiOqNjC21+oWvfW2D4Ub0nRka/ojngfGe9qw3\n"
"jFrE31TMnqKOc+HmWFB43AwAbNS78tvaxw==\n"
"-----END EC PRIVATE KEY-----\n";



static const char amazon_root_ca[] =
"-----BEGIN CERTIFICATE-----\n"
"MIIBtjCCAVugAwIBAgITBmyf1XSXNmY/Owua2eiedgPySjAKBggqhkjOPQQDAjA5\n"
"MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6b24g\n"
"Um9vdCBDQSAzMB4XDTE1MDUyNjAwMDAwMFoXDTQwMDUyNjAwMDAwMFowOTELMAkG\n"
"A1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJvb3Qg\n"
"Q0EgMzBZMBMGByqGSM49AgEGCCqGSM49AwEHA0IABCmXp8ZBf8ANm+gBG1bG8lKl\n"
"ui2yEujSLtf6ycXYqm0fc4E7O5hrOXwzpcVOho6AF2hiRVd9RFgdszflZwjrZt6j\n"
"QjBAMA8GA1UdEwEB/wQFMAMBAf8wDgYDVR0PAQH/BAQDAgGGMB0GA1UdDgQWBBSr\n"
"ttvXBp43rDCGB5Fwx5zEGbF4wDAKBggqhkjOPQQDAgNJADBGAiEA4IWSoxe3jfkr\n"
"BqWTrBqYaGFy+uGh0PsceGCmQ5nFuMQCIQCcAu/xlJyzlvnrxir4tiz+OpAUFteM\n"
"YyRIHN8wfdVoOw==\n"
"-----END CERTIFICATE-----\n";


static const char ec2_fota_cert[] =
"-----BEGIN CERTIFICATE-----\n"
"MIIDDzCCAfegAwIBAgIUUE72ypiBTBiKkH1o1ofPeBbT+aEwDQYJKoZIhvcNAQEL\n"
"BQAwFzEVMBMGA1UEAwwMMTguMjA4LjI1MC45MB4XDTI2MDEyNDEzMDEyNloXDTI3\n"
"MDEyNDEzMDEyNlowFzEVMBMGA1UEAwwMMTguMjA4LjI1MC45MIIBIjANBgkqhkiG\n"
"9w0BAQEFAAOCAQ8AMIIBCgKCAQEAm5Qee4IWtqsKKoN90ZVx96EXeFW5ykYnC9nu\n"
"ph1oYY5t1xOFTEoZB4/nx3BUVoOiAJFV4bk1qgJ9O+EEE8O1nRlrEgywvzsVu4UQ\n"
"6WuEzwX34ht/0ienJJ88PUazvovAl5snMeE0Td9D3KXCmF0+r2LLnpNpmWDqiXVT\n"
"MBwDW9vk3Pe+00+Cspx8zcEct6gHyn0ODzHK7D9gORck7QC4+cH3ItPRre4EZjIl\n"
"jz+Xj/nm67Qx5aW2ckyv4YVB9RZjdhrfb8A3fVssYNpffLIOtHMZ9i6NgPUfPKXT\n"
"iifrzsV3DMkBrFfWQP8kWXXyPBF9wy9cyS49ER3povIfXAuxfwIDAQABo1MwUTAd\n"
"BgNVHQ4EFgQU9NMqZH8SBX7FLdSpkchpV1QM9aMwHwYDVR0jBBgwFoAU9NMqZH8S\n"
"BX7FLdSpkchpV1QM9aMwDwYDVR0TAQH/BAUwAwEB/zANBgkqhkiG9w0BAQsFAAOC\n"
"AQEAHGdrBFtVWqBXJrBGZzutHMFajHR0OaZxkxqpQGEssTiQjRJ7YGlv/CvG7dgz\n"
"IB8/ygvbGqN6vdXBjoHCencqHfY2qEUVELprbVtUTmmxcLrbAh65zROckTYyyFzL\n"
"3jXTxS05toPwmrnGiWd/1X6q0fgr2qgm2hg+WDchgvByxGtRubEVWdlKu82ybUCW\n"
"CnH449DiWS3kuCguBFXJigiERlS60IFSCBqnfCMOLC5TG/op9VUp0WBggNzfmHW+\n"
"vMW6Zc2FmIOoLbWLhseXPtn5Ujsp/glsD+y/q0aFHmVDIg3FLz626Fb4Y9hURSMU\n"
"devxai9cf80/Y9mJ/lTY3b7Kdw==\n"
"-----END CERTIFICATE-----\n";


#endif /* CERTIFICATES_H_ */