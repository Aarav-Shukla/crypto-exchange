# Local infrastructure

Run Compose from the repository root. The only container today is PostgreSQL,
bound to loopback. The named volume retains data across restarts. Changing
.env after initialization does not rotate the database password.
Future node containers need separate storage, identities and TCP ports.
