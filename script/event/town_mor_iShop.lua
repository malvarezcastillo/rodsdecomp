LoadMesData("msg_town_morrocc_ItemShop.msg")
local local1 = 0
local local2 = 0
local2 = GetShopGoodwill(1, 1)
SetBranch(1)
SetMes(0)
WaitTime(0.5)
while local1 == 0 do
  if GetBranchResult() == 0 then
    Fadeout(true, true, 0, 20)
    WaitFade()
    ShopMenuStart(2)
    LoadMesData("msg_town_morrocc_ItemShop.msg")
    Fadein(true, true, 20)
    WaitFade()
  elseif GetBranchResult() == 1 then
    Fadeout(true, true, 0, 20)
    WaitFade()
    ShopMenuStart(3)
    LoadMesData("msg_town_morrocc_ItemShop.msg")
    Fadein(true, true, 20)
    WaitFade()
  elseif GetBranchResult() == 2 then
    SetMes(1)
    WaitTime(0.5)
    local1 = 1
  end
  if local1 == 0 then
    SetBranch(1)
    if GetShopGoodwill(1, 1) == local2 then
      SetMes(2)
      WaitTime(0.5)
    else
      local2 = GetShopGoodwill(1, 1)
      if local2 == 1 then
        SetMes(3)
        WaitTime(0.5)
      elseif local2 == 2 then
        SetMes(4)
        WaitTime(0.5)
      else
        SetMes(5)
        WaitTime(0.5)
      end
    end
  end
end
UnloadMesData()
