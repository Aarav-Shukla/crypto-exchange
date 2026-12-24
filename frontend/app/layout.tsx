import "./globals.css";
import type { ReactNode } from "react";

export const metadata = { title: "Exchange sandbox" };

export default function Layout({ children }: { children: ReactNode }) {
  return <html lang="en"><body>{children}</body></html>;
}
