#pragma once

#include <string>
#include <vector>
#include "parts.hpp"
#include "strex.hpp"

namespace tcash_core::parts {
struct AccountColumnHeaders {
    static std::string GetTransactionPart(parts::Transaction& t,
        parts::HeaderIndexes index) {
        switch (index) {
            case parts::HeaderIndexes::kDate:
                return t.date;
            case parts::HeaderIndexes::kMemo:
                return t.memo;
            case parts::HeaderIndexes::kTransfer:
                return t.transfer;
            case parts::HeaderIndexes::kReconciled:
                return std::to_string(t.reconciled);
            case parts::HeaderIndexes::kDebit:
                return std::to_string(t.debit);
            case parts::HeaderIndexes::kCredit:
                return std::to_string(t.credit);
            case parts::HeaderIndexes::kERROR_INDEX:
                return "";
        }
        return "";
    }

    static void SetTransactionField(parts::Transaction& t,
        parts::HeaderIndexes index, std::unique_ptr<char[]>& uptr_buffer) {
        std::string buffer(uptr_buffer.get());
        switch (index) {
            case parts::HeaderIndexes::kDate:
                t.date = buffer;
                break;
            case parts::HeaderIndexes::kMemo:
                t.memo= buffer;
                break;
            case parts::HeaderIndexes::kTransfer:
                t.transfer = buffer;
                break;
            case parts::HeaderIndexes::kReconciled:
                t.reconciled = (buffer == "y");
                break;
            case parts::HeaderIndexes::kDebit:
                t.debit = helper::strex::ConvertMoneyToDecimal(buffer);
                break;
            case parts::HeaderIndexes::kCredit:
                t.credit = helper::strex::ConvertMoneyToDecimal(buffer);
                break;
            case parts::HeaderIndexes::kERROR_INDEX:
                break;
        }
    }

    static std::string GetTransactionField(const parts::Transaction& t,
        parts::HeaderIndexes index)
    {
        switch (index) {
            case parts::HeaderIndexes::kDate:
                return t.date;
            case parts::HeaderIndexes::kMemo:
                return t.memo;
            case parts::HeaderIndexes::kTransfer:
                return t.transfer;
            case parts::HeaderIndexes::kReconciled:
                return t.reconciled ? "y" : "n";
            case parts::HeaderIndexes::kDebit:
                return helper::strex::ConvertDecimalToMoney(t.debit);
            case parts::HeaderIndexes::kCredit:
                return helper::strex::ConvertDecimalToMoney(t.credit);
            case parts::HeaderIndexes::kERROR_INDEX:
                return "";
        }
        return "";
    }

    static const std::vector<std::string>& GetHeaderStrings() {
        static const std::vector<std::string> headers {
            "DATE", "MEMO", "TRANSFER", "RECONCILED", "DEBIT", "CREDIT"
        };
        return headers;
    }

    static const std::vector<parts::HeaderColumnMeta>& GetHeaderMeta() {
        static const std::vector<parts::HeaderColumnMeta> meta = {
            {
                1,
                2,
                parts::HeaderIndexes::kDate,
                GetHeaderStrings()[static_cast<int>(
                    parts::HeaderIndexes::kDate)],
                parts::ProcessType::kString
            },
            {
                1,
                15,
                parts::HeaderIndexes::kMemo,
                GetHeaderStrings()[static_cast<int>(
                    parts::HeaderIndexes::kMemo)],
                parts::ProcessType::kString
            },
            {
                1,
                30,
                parts::HeaderIndexes::kTransfer,
                GetHeaderStrings()[static_cast<int>(
                    parts::HeaderIndexes::kTransfer)],
                parts::ProcessType::kString
            },
            {
                1,
                50,
                parts::HeaderIndexes::kReconciled,
                GetHeaderStrings()[static_cast<int>(
                    parts::HeaderIndexes::kReconciled)],
                parts::ProcessType::kBoolYesNo
            },
            {
                1,
                75,
                parts::HeaderIndexes::kDebit,
                GetHeaderStrings()[static_cast<int>(
                    parts::HeaderIndexes::kDebit)],
                parts::ProcessType::kMoney
            },
            {
                1,
                90,
                parts::HeaderIndexes::kCredit,
                GetHeaderStrings()[static_cast<int>(
                    parts::HeaderIndexes::kCredit)],
                parts::ProcessType::kMoney
            }
        };
        return meta;
    }
};
}
