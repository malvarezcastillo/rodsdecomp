UnloadMesData()
LoadMesData("s0101c.msg")
if CheckGameFlag(1300) == true and CheckGameFlag(1301) == false then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if GetItemNum(1, 26) >= 1 then
      SetShopGoodwill(0, 2, 2, 0)
      ChangeScript("/script/sub04/sub_0101d.lbn")
      return
    else
      SetMes(1)
      WaitTime(0.5)
    end
  else
    SetMes(2)
    WaitTime(0.5)
  end
end
UnloadMesData()
LoadMesData("msg_town_pro_WeaponShop.msg")
local local1 = 0
local local2 = 0
local2 = GetShopGoodwill(0, 2)
SetBranch(1)
if CheckGameFlag(1301) == true then
  SetMes(5)
  WaitTime(0.5)
else
  SetMes(0)
  WaitTime(0.5)
end
while local1 == 0 do
  if GetBranchResult() == 0 then
    Fadeout(true, true, 0, 20)
    WaitFade()
    ShopMenuStart(0)
    LoadMesData("msg_town_pro_WeaponShop.msg")
  elseif GetBranchResult() == 1 then
    Fadeout(true, true, 0, 20)
    WaitFade()
    ShopMenuStart(1)
    LoadMesData("msg_town_pro_WeaponShop.msg")
  elseif CheckGameFlag(1301) == true then
    SetMes(6)
    WaitTime(0.5)
    local1 = 1
  else
    SetMes(1)
    WaitTime(0.5)
    local1 = 1
  end
  if local1 == 0 then
    if GetShopGoodwill(0, 2) == 3 and CheckGameFlag(1301) == false then
      SetShopGoodwill(0, 2, 2, -1)
      if GetGameProgress() >= 501 and CheckGameFlag(1300) == false then
        ChangeScript("/script/sub04/sub_0101b.lbn")
        return
      end
    end
    Fadein(true, true, 20)
    WaitFade()
    SetBranch(1)
    if CheckGameFlag(1301) == true then
      SetMes(7)
      WaitTime(0.5)
    elseif GetShopGoodwill(0, 2) == local2 then
      SetMes(2)
      WaitTime(0.5)
    else
      local2 = GetShopGoodwill(0, 2)
      if local2 == 1 then
        SetMes(3)
        WaitTime(0.5)
      else
        SetMes(4)
        WaitTime(0.5)
      end
    end
  end
end
UnloadMesData()
