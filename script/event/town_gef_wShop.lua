UnloadMesData()
LoadMesData("s0102c.msg")
if CheckGameFlag(1303) == true and CheckGameFlag(1305) == false then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1304) == true then
      SetShopGoodwill(0, 0, 2, 0)
      ChangeScript("/script/sub04/sub_0102d.lbn")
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
LoadMesData("msg_town_geffen_weaponShop.msg")
local local1 = 0
local local2 = 0
local2 = GetShopGoodwill(0, 0)
SetBranch(1)
if CheckGameFlag(1305) == true then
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
    LoadMesData("msg_town_geffen_WeaponShop.msg")
  elseif GetBranchResult() == 1 then
    Fadeout(true, true, 0, 20)
    WaitFade()
    ShopMenuStart(1)
    LoadMesData("msg_town_geffen_WeaponShop.msg")
  elseif CheckGameFlag(1305) == true then
    SetMes(6)
    WaitTime(0.5)
    local1 = 1
  else
    SetMes(1)
    WaitTime(0.5)
    local1 = 1
  end
  if local1 == 0 then
    if GetShopGoodwill(0, 0) == 3 and CheckGameFlag(1305) == false then
      SetShopGoodwill(0, 0, 2, -1)
      if GetGameProgress() >= 501 and CheckGameFlag(1303) == false then
        ChangeScript("/script/sub04/sub_0102b.lbn")
        return
      end
    end
    Fadein(true, true, 20)
    WaitFade()
    SetBranch(1)
    if CheckGameFlag(1305) == true then
      SetMes(7)
      WaitTime(0.5)
    elseif GetShopGoodwill(0, 0) == local2 then
      SetMes(2)
      WaitTime(0.5)
    else
      local2 = GetShopGoodwill(0, 0)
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
