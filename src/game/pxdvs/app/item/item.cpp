#include <dolphin/types.h>
#include <game/gcptr.h>
#include <game/statusval.h>

struct ITEM {
    u16 id;
    u16 num;
};

extern "C" {
u16* currentPriorityTbl;
u32 currentPriorityTblQuantity;
extern u16 item_ball_sort[];
extern u32 item_ball_sort_number;
extern u16 item_dougu_sort[];
extern u32 item_dougu_sort_number;
extern u32* item_data_index_number;

u32 itemDB_GetName(u16 id);
u16 item_GetItemDataId(ITEM* item);
u16 item_GetNum(ITEM* item);
void item_SetItemDataId(ITEM* item, u16 value);
void item_SetNum(ITEM* item, u16 value);

u32 fightItemBiosGetBuff(void* p);
u32 fightItemBiosGetCount(void* p);
u16 fightItemBiosGetItemDataId(void* p);
u16 fightItemBiosGetTargetDataId(void* p);
void fightItemBiosSetBuff(void* p, u32 v);
void fightItemBiosSetCount(void* p, u32 v);
void fightItemBiosSetItemDataId(void* p, u16 v);
void fightItemBiosSetTargetDataId(void* p, u16 v);
u32 itemBallDataBiosGetDowninWzxDataId(u8* p);
u32 itemBallDataBiosGetFightKoukaDataId(u8* p);
u32 itemBallDataBiosGetInWzxDataId(u8* p);
u32 itemBallDataBiosGetOpenWzxDataId(u8* p);
u32 itemBallDataBiosGetOutWzxDataId(u8* p);
u8* itemBallDataBiosGetPtr(u16 idx);
u32 itemBallDataBiosGetSnatchAttackWzxDataId(u8* p);
u32 itemBallDataBiosGetSnatchBalllandWzxDataId(u8* p);
u32 itemBallDataBiosGetSnatchMissWzxDataId(u8* p);
u32 itemBallDataBiosGetSnatchPokeoutWzxDataId(u8* p);
u32 itemBallDataBiosGetSnatchShakeWzxDataId(u8* p);
u32 itemBallDataBiosGetSnatchSnatchWzxDataId(u8* p);
u32 itemBallDataBiosGetThrowWzxDataId(u8* p);
void itemBallDataBiosSetFightKoukaDataId(u8* p, u16 val);
u32 itemBiosGetItemDataId(u8* p);
u32 itemBiosGetNum(u8* p);
void itemBiosSetItemDataId(u8* p, u16 val);
void itemBiosSetNum(u8* p, u16 val);
u32 itemDataBiosGetBuff(u8* p);
u32 itemDataBiosGetDoc(u8* p);
u32 itemDataBiosGetFightUseKoukaDataId(u8* p);
s32 itemDataBiosGetImportant(u8* p);
u32 itemDataBiosGetItemSoubiDataId(u8* p);
u8 itemDataBiosGetKind(u8* p);
u32 itemDataBiosGetName(u8* p);
u32 itemDataBiosGetPrice(u8* p);
u8* itemDataBiosGetPtr(u16 index);
s32 itemDataBiosGetUseFriend(u8* p, u16 idx);
s32 itemDataBiosGetUseful(u8* p);
void itemDataBiosSetBuff(u8* p, u32 val);
void itemDataBiosSetDoc(u8* p, u32 val);
void itemDataBiosSetFightUseKoukaDataId(u8* p, u16 val);
void itemDataBiosSetImportant(u8* p, u8 val);
void itemDataBiosSetItemSoubiDataId(u8* p, u16 val);
void itemDataBiosSetKind(u8* p, u8 val);
void itemDataBiosSetName(u8* p, u32 val);
void itemDataBiosSetPrice(u8* p, u16 val);
void itemDataBiosSetUseFriend(u8* p, u16 idx, s8 val);
void itemDataBiosSetUseful(u8* p, u8 val);
u16 itemSoubiDataBiosGetFightKoukaDataId(u8* p);
u8* itemSoubiDataBiosGetPtr(u16 idx);
}

static void _itemSortAry(ITEM* ary, u16 n, u8 mode);

static inline bool itemIdOk(u16 id) {
    if (itemDB_GetName(id) == 0) return false;
    if (id >= *item_data_index_number) return false;
    return true;
}

static inline bool itemCV(ITEM* p) {
    if (p == 0) return false;
    u16 id = item_GetItemDataId(p);
    if (id == 0) return false;
    if (!itemIdOk(id)) return false;
    return true;
}

static inline bool itemOk(ITEM* p) {
    return itemCV(p);
}

static inline bool itemIs(ITEM* p, u16 id) {
    if (p == 0) return false;
    if (!itemOk(p)) return false;
    if (id == item_GetItemDataId(p)) return true;
    return false;
}

static inline void itemSwapI(ITEM* a, ITEM* b) {
    if (a != 0 && b != 0) {
        u16 num;
        u16 id = a->id;
        num = a->num;
        a->id = b->id;
        a->num = b->num;
        b->id = id;
        b->num = num;
    }
}

static inline ITEM* itemAt(ITEM* a, u16 i) {
    return &a[i];
}

static inline ITEM* itemFindAny(ITEM* ary, u16 n, u16 id) {
    if (ary == 0) return 0;
    if (!itemIdOk(id)) return 0;
    for (u16 i = 0; i < n; i++) {
        if (itemIs((ITEM*)(itemAt(ary, i)), id)) return ary + i;
    }
    return 0;
}

static inline ITEM* itemFindNotFull(ITEM* ary, u16 n, u16 id, u16 max) {
    if (ary == 0) return 0;
    if (!itemIdOk(id)) return 0;
    for (u16 i = 0; i < n; i++) {
        ITEM* p = itemAt(ary, i);
        if (itemIs(p, id) && item_GetNum(p) < max) return ary + i;
    }
    return 0;
}

static inline ITEM* itemFindEmpty(ITEM* ary, u16 n, u16 id) {
    if (ary == 0) return 0;
    if (!itemIdOk(id)) return 0;
    for (u16 i = 0; i < n; i++) {
        ITEM* p = itemAt(ary, i);
        if (!itemOk(p)) return ary + i;
    }
    return 0;
}

static inline s32 itemAddOne(ITEM* p, u16 id, u16 cnt, u16 max) {
    if (p == 0) return -1;
    if (!itemIdOk(id)) return -1;
    if (!itemIs(p, id)) return -1;
    if (p == 0) return -1;
    if (!itemCV(p)) return -1;
    s32 total = item_GetNum(p);
    s32 over;
    total += cnt;
    if (total > (s32)max) {
        over = total - max;
        total = max;
    } else {
        over = 0;
    }
    item_SetNum(p, (u16)total);
    return over;
}

static inline s32 itemAddCount(ITEM* p, u16 cnt, u16 max) {
    if (p == 0) return -1;
    if (!itemCV(p)) return -1;
    s32 total = item_GetNum(p);
    s32 over;
    total += cnt;
    if (total > (s32)max) {
        over = total - max;
        total = max;
    } else {
        over = 0;
    }
    item_SetNum(p, (u16)total);
    return over;
}

static inline s32 itemAddNew(ITEM* p, u16 id, u16 cnt, u16 max) {
    if (p == 0) return -1;
    if (!itemIdOk(id)) return -1;
    if (p != 0) {
        item_SetItemDataId(p, 0);
        item_SetNum(p, 0);
    }
    item_SetItemDataId(p, id);
    s32 r = itemAddCount(p, cnt, max);
    if (r < 0) return r;
    return r;
}

static inline s32 itemDecOne(ITEM* p, u16 id, u16 cnt) {
    if (p == 0) return -1;
    if (!itemIdOk(id)) return -1;
    if (!itemIs(p, id)) return -1;
    if (p == 0) return -1;
    if (!itemOk(p)) return -1;
    s32 left = item_GetNum(p);
    s32 over;
    left -= cnt;
    if (left < 0) {
        over = cnt - left;
        left = 0;
    } else {
        over = 0;
    }
    item_SetNum(p, (u16)left);
    if (left <= 0 && p != 0) {
        item_SetItemDataId(p, 0);
        item_SetNum(p, 0);
    }
    return over;
}

static inline int itemPriorityOf(int id) {
    u16* t = currentPriorityTbl;
    int i;
    for (i = 0; i < currentPriorityTblQuantity; t++, i++) {
        if (id == *t) return i;
    }
    return 0;
}

static inline int itemPriorityCmp(ITEM* a, ITEM* b) {
    int idA = item_GetItemDataId(a);
    int idB = item_GetItemDataId(b);
    return itemPriorityOf(idA) - itemPriorityOf(idB);
}

extern "C" {

void itemSortAryByPriority(void* ary, u16 n, s32 type) {
    if (type == 2) {
        currentPriorityTbl = item_dougu_sort;
        currentPriorityTblQuantity = item_dougu_sort_number;
    } else if (type == 1) {
        currentPriorityTbl = item_ball_sort;
        currentPriorityTblQuantity = item_ball_sort_number;
    }
    ITEM* a = (ITEM*)ary;
    if (a != 0 && n != 0) {
        int j;
        int i;
        ITEM* q;
        ITEM* p = a;
        int last = n - 1;
        for (i = 0; i < last; p++, i++) {
            if (itemOk(p)) {
                j = i + 1;
                q = a + j;
                for (; j < (int)n; q++, j++) {
                    if (itemOk(q)) {
                        if (itemPriorityCmp(p, q) > 0) itemSwapI(p, q);
                    }
                }
            }
        }
    }
}

s32 itemCheckAddItemDataIdAry(void* aryv, u16 n, u16 id, u16 cnt, u8 flag) {
    ITEM* ary = (ITEM*)aryv;
    ITEM* p;
    s32 r;
    u16 i;
    if (ary == 0) return -1;
    if (!itemIdOk(id)) return -1;
    if (flag == 0) {
        p = itemFindAny(ary, n, id);
        if (p != 0) {
            r = cnt - item_GetNum(p);
        } else {
            ITEM* e = itemFindEmpty(ary, n, id);
            if (e != 0) r = cnt;
            else r = 0;
        }
    } else {
        r = 0;
        for (i = 0; i < n; i++) {
            p = &ary[i];
            if (!itemOk(p)) {
                r += cnt;
            } else if (itemIs(p, id) == 1) {
                r += cnt - item_GetNum(p);
            }
        }
    }
    return r;
}

void itemReplace(void* a, void* b) {
    itemSwapI((ITEM*)a, (ITEM*)b);
}

s32 itemDecItemDataIdAry(ITEM* ary, u16 n, u16 id, u32 cnt_in, s16 slot, u16 unused, u8 mode) {
    u32 cnt = cnt_in;
    if (ary == 0) return -1;
    if (!itemIdOk(id)) return -1;
    u8 sort = 0;
    if (slot < 0) {
        cnt &= 0xFFFF;
        do {
            ITEM* p = itemFindAny(ary, n, id);
            if (p == 0) break;
            s32 r = itemDecOne(p, id, cnt);
            if (r < 0) return r;
            if (!itemOk(p)) sort = 1;
            cnt = r;
        } while ((s32)cnt > 0);
    } else {
        ITEM* p = ary + slot;
        cnt = itemDecOne(p, id, cnt);
        if (!itemOk(p)) sort = 1;
    }
    if (sort == 1) _itemSortAry(ary, n, mode);
    return cnt;
}

static inline u8 itemCheckDataId(u16 itemID) {
    if (itemDB_GetName(itemID) == 0) {
        return 0;
    }
    if (itemID >= *item_data_index_number) {
        return 0;
    }
    return 1;
}

static inline u8 itemCheckSlot(ITEM* slot) {
    if (slot == 0) {
        return 0;
    }
    u16 itemID = item_GetItemDataId(slot);
    if (itemID == 0) {
        return 0;
    }
    if (itemCheckDataId(itemID) == 0) {
        return 0;
    }
    return 1;
}

static inline void itemSwapSlot(ITEM* first, ITEM* second) {
    if (first == 0) {
        return;
    }
    if (second == 0) {
        return;
    }
    ITEM tmp;
    tmp.id = first->id;
    tmp.num = first->num;
    first->id = second->id;
    first->num = second->num;
    second->id = tmp.id;
    second->num = tmp.num;
}

static inline u8 itemCheckSlotDataId(ITEM* slot, u16 itemID) {
    if (slot == 0) {
        return 0;
    }
    if (itemCheckSlot(slot) == 0) {
        return 0;
    }
    if (item_GetItemDataId(slot) == itemID) {
        return 1;
    }
    return 0;
}

static inline ITEM* itemSearchSlot(ITEM* items, u16 count, u16 itemID, u8 searchMode, u16 maxQuantity) {
    if (items == 0) {
        return 0;
    }
    if (!itemCheckDataId(itemID)) {
        return 0;
    }
    for (u16 i = 0; i < count; i++) {
        if (searchMode == 2) {
            if (!itemCheckSlot(&items[i])) {
                return &items[i];
            }
        } else {
            if (itemCheckSlotDataId(&items[i], itemID)) {
                if (searchMode == 1) {
                    if (item_GetNum(&items[i]) < maxQuantity) {
                        return &items[i];
                    }
                } else {
                    return &items[i];
                }
            }
        }
    }
    return 0;
}

static inline s32 itemAddSlotNum(ITEM* slot, u16 num, u16 maxQuantity) {
    if (slot == 0) {
        return -1;
    }
    if (!itemCheckSlot(slot)) {
        return -1;
    }
    s32 newNum;
    s32 rest;
    newNum = item_GetNum(slot);
    newNum += num;
    if (newNum > maxQuantity) {
        rest = newNum - maxQuantity;
        newNum = maxQuantity;
    } else {
        rest = 0;
    }
    item_SetNum(slot, newNum);
    return rest;
}

static inline s32 itemAddItemDataId(ITEM* slot, u16 itemID, u16 num, u16 maxQuantity) {
    if (slot == 0) {
        return -1;
    }
    if (!itemCheckDataId(itemID)) {
        return -1;
    }
    if (!itemCheckSlotDataId(slot, itemID)) {
        return -1;
    }
    return itemAddSlotNum(slot, num, maxQuantity);
}

static inline void itemInitSlot(ITEM* slot) {
    if (slot != 0) {
        item_SetItemDataId(slot, 0);
        item_SetNum(slot, 0);
    }
}

static inline s32 itemAddNewItemDataId(ITEM* slot, u16 itemID, u16 num, u16 maxQuantity) {
    if (slot == 0) {
        return -1;
    }
    if (!itemCheckDataId(itemID)) {
        return -1;
    }
    itemInitSlot(slot);
    item_SetItemDataId(slot, itemID);
    s32 rest = itemAddSlotNum(slot, num, maxQuantity);
    if (rest < 0) {
        return rest;
    }
    return rest;
}

s32 itemAddItemDataIdAry(ITEM* items, u16 count, u16 itemID, u16 quantity, s16 firstSlot, u16 maxQuantity,
                         u8 sortMode, u8 insertionMode) {
    if (items == 0) {
        return -1;
    }
    if (!itemCheckDataId(itemID)) {
        return -1;
    }

    s32 rest = quantity;
    u8 sortNeeded = 0;
    ITEM* slot;

    if (insertionMode == 0) {
        slot = itemSearchSlot(items, count, itemID, 0, maxQuantity);
        if (slot != 0) {
            if (item_GetNum(slot) < maxQuantity) {
                s32 remaining = itemAddItemDataId(slot, itemID, rest, maxQuantity);
                if (remaining < 0) {
                    return remaining;
                }
                rest = remaining;
            }
        } else {
            slot = itemSearchSlot(items, count, itemID, 2, maxQuantity);
            if (slot != 0) {
                s32 remaining = itemAddNewItemDataId(slot, itemID, rest, maxQuantity);
                if (remaining < 0) {
                    return remaining;
                }
                rest = remaining;
                sortNeeded = 1;
            }
        }
    } else if (firstSlot < 0) {
        while (true) {
            slot = itemSearchSlot(items, count, itemID, 1, maxQuantity);
            if (slot != 0) {
                s32 remaining = itemAddItemDataId(slot, itemID, rest, maxQuantity);
                if (remaining < 0) {
                    return remaining;
                }
                rest = remaining;
            } else {
                slot = itemSearchSlot(items, count, itemID, 2, maxQuantity);
                if (slot == 0) {
                    break;
                }
                s32 remaining = itemAddNewItemDataId(slot, itemID, rest, maxQuantity);
                if (remaining < 0) {
                    return remaining;
                }
                sortNeeded = 1;
                rest = remaining;
            }
            if (rest <= 0) {
                break;
            }
        }
    } else {
        rest = itemAddItemDataId(&items[firstSlot], itemID, quantity, maxQuantity);
    }

    if (sortNeeded == 1) {
        _itemSortAry(items, count, sortMode);
    }
    return rest;
}

s32 itemGetQuantityInAry(ITEM* ary, u16 n, u16 id, u16 unused) {
    if (ary == 0) return 0;
    if (!itemIdOk(id)) return 0;
    s32 total = 0;
    for (s32 i = 0; i < (s32)n; i++) {
        ITEM* p = &ary[i];
        if (itemIs(p, id)) total += item_GetNum(p);
    }
    return total;
}

s32 itemSearchItemDataIdAry(void* aryv, u16 n, u16 id, u8 mode, u16 max) {
    ITEM* ary = (ITEM*)aryv;
    u16 i;
    if (ary == 0) return 0;
    if (!itemIdOk(id)) return 0;
    for (i = 0; i < n; i++) {
        if (mode == 2) {
            ITEM* p = itemAt(ary, i);
            if (!itemCV(p)) return (GCsptr)(ary + i);
        } else {
            ITEM* p = itemAt(ary, i);
            if (itemIs(p, id)) {
                if (mode == 1) {
                    if (item_GetNum(p) < max) return (GCsptr)(ary + i);
                } else {
                    return (GCsptr)(ary + i);
                }
            }
        }
    }
    return 0;
}

}

static void _itemSortAry(ITEM* items, u16 num, u8 mode) {
    s32 i;
    s32 j;

    if (items == 0) {
        return;
    }
    if (num == 0) {
        return;
    }

    if (mode == 0 || mode == 1) {
        for (i = 0; i < num - 1; i++) {
            ITEM* slot = &items[i];
            if (!itemCheckSlot(slot)) {
                for (j = i + 1; j < num; j++) {
                    if (itemCheckSlot(&items[j]) == 1) {
                        itemSwapSlot(slot, &items[j]);
                        break;
                    }
                }
            }
        }
    }

    if (mode == 1) {
        for (i = 0; i < num - 1; i++) {
            ITEM* slot = &items[i];
            if (itemCheckSlot(slot)) {
                for (j = i + 1; j < num; j++) {
                    ITEM* other = &items[j];
                    if (itemCheckSlot(other)) {
                        u16 itemID = item_GetItemDataId(slot);
                        u16 otherItemID = item_GetItemDataId(other);
                        if (itemID > otherItemID) {
                            itemSwapSlot(slot, other);
                        }
                    }
                }
            }
        }
    }
}

extern "C" {

bool itemDataCheckValid(u16 id) {
    if (itemDB_GetName(id) == 0) return false;
    return id < *item_data_index_number;
}

bool itemCheckValid(void* p) {
    if (p == 0) return false;
    u16 id = item_GetItemDataId((ITEM*)p);
    if (id == 0) return false;
    return itemIdOk(id) != 0;
}

void itemInitAry(void* aryv, u16 n) {
    ITEM* ary = (ITEM*)aryv;
    if (ary != 0) {
        ITEM* p;
        for (u16 i = 0; i < n; i++) {
            p = &ary[i];
            if (p != 0) {
                item_SetItemDataId(p, 0);
                item_SetNum(p, 0);
            }
        }
    }
}

void itemSetStatus(u8* p, u16 id, u16 kind, u16 idx, s32 value) {
    if (kind == 0 || kind >= 0x23) return;
    if (kind < 0xB) {
        p = itemDataBiosGetPtr(id);
        if (p == 0) return;
    } else if (kind < 0x18) {
        p = itemBallDataBiosGetPtr(id);
        if (p == 0) return;
    } else if (p == 0) {
        return;
    }
    switch (kind) {
    case 1: itemDataBiosSetName(p, value); break;
    case 2: itemDataBiosSetKind(p, value); break;
    case 3: itemDataBiosSetPrice(p, value); break;
    case 4: itemDataBiosSetImportant(p, value != 0); break;
    case 5: itemDataBiosSetUseful(p, value != 0); break;
    case 6: itemDataBiosSetDoc(p, value); break;
    case 7: itemDataBiosSetItemSoubiDataId(p, value); break;
    case 8: itemDataBiosSetFightUseKoukaDataId(p, value); break;
    case 9: itemDataBiosSetUseFriend(p, idx, value); break;
    case 10: itemDataBiosSetBuff(p, value);
    case 12: itemBallDataBiosSetFightKoukaDataId(p, value); break;
    case 27: itemBiosSetItemDataId(p, value); break;
    case 28: itemBiosSetNum(p, value); break;
    case 30: fightItemBiosSetItemDataId(p, value); break;
    case 31: fightItemBiosSetTargetDataId(p, value); break;
    case 32: fightItemBiosSetCount(p, value); break;
    case 33: fightItemBiosSetBuff(p, value); break;
    }
}

StatusU32 itemGetStatus(void* entry, u16 id, u16 kind, u16 idx) {
    u8* p = (u8*)entry;
    if (kind == 0 || kind >= 0x23) return 0;
    if (kind < 0xB) {
        p = itemDataBiosGetPtr(id);
        if (p == 0) return 0;
    } else if (kind < 0x18) {
        p = itemBallDataBiosGetPtr(id);
        if (p == 0) return 0;
    } else if (kind < 0x1A) {
        p = itemSoubiDataBiosGetPtr(id);
        if (p == 0) return 0;
    } else if (p == 0) {
        return 0;
    }
    switch (kind) {
    case 1: return itemDataBiosGetName(p);
    case 2: return itemDataBiosGetKind(p);
    case 3: return (u16)itemDataBiosGetPrice(p);
    case 4: return (u8)itemDataBiosGetImportant(p);
    case 5: return (u8)itemDataBiosGetUseful(p);
    case 6: return itemDataBiosGetDoc(p);
    case 7: return (u16)itemDataBiosGetItemSoubiDataId(p);
    case 8: return (u16)itemDataBiosGetFightUseKoukaDataId(p);
    case 9: return (s8)itemDataBiosGetUseFriend(p, idx);
    case 10: return itemDataBiosGetBuff(p);
    case 12: return (u16)itemBallDataBiosGetFightKoukaDataId(p);
    case 13: return itemBallDataBiosGetInWzxDataId(p);
    case 14: return itemBallDataBiosGetOpenWzxDataId(p);
    case 15: return itemBallDataBiosGetOutWzxDataId(p);
    case 16: return itemBallDataBiosGetDowninWzxDataId(p);
    case 17: return itemBallDataBiosGetThrowWzxDataId(p);
    case 18: return itemBallDataBiosGetSnatchAttackWzxDataId(p);
    case 19: return itemBallDataBiosGetSnatchBalllandWzxDataId(p);
    case 20: return itemBallDataBiosGetSnatchMissWzxDataId(p);
    case 21: return itemBallDataBiosGetSnatchPokeoutWzxDataId(p);
    case 22: return itemBallDataBiosGetSnatchShakeWzxDataId(p);
    case 23: return itemBallDataBiosGetSnatchSnatchWzxDataId(p);
    case 25: return (u16)itemSoubiDataBiosGetFightKoukaDataId(p);
    case 27: return (u16)itemBiosGetItemDataId(p);
    case 28: return (u16)itemBiosGetNum(p);
    case 30: return (u16)fightItemBiosGetItemDataId(p);
    case 31: return (u16)fightItemBiosGetTargetDataId(p);
    case 32: return fightItemBiosGetCount(p);
    case 33: return fightItemBiosGetBuff(p);
    }
    return 0;
}

}
