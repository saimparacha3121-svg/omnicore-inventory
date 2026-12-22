using System;
using System.Collections.Generic;
using System.Linq;

namespace OmniCore.Services
{
    public record InventoryOrderLine(string Sku, int Quantity, decimal UnitPrice);

    public sealed class BillingSyncService
    {
        public decimal CommitBatchOrder(IReadOnlyList<InventoryOrderLine> lines, decimal taxRate = 0.05m)
        {
            if (lines == null || lines.Count == 0)
                throw new ArgumentException("Order batch must contain at least one SKU line.");

            decimal subtotal = lines.Sum(l => l.Quantity * l.UnitPrice);
            return Math.Round(subtotal * (1m + taxRate), 2);
        }
    }
}
