local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
local local2 = 0
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.88,
  Y = 0,
  Z = 0.96,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.4,
  Y = 0.0078,
  Z = 0.25
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 15,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_swd.lbn",
  X = 0.25,
  Y = 0.0078,
  Z = -1.05,
  Rot = 1
}
if GetGameProgress() >= 1400 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 13,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/root_dnight.lbn",
    X = -1.088623,
    Y = 0.00781,
    Z = 0.478271,
    Rot = 1
  }
end
if GetGameProgress() >= 1400 and CheckGameFlag(1845) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 88,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/guild/gld_dld.lbn",
    X = -0.028809,
    Y = 0.00781,
    Z = 0.460938,
    Rot = 2
  }
end
local local3 = 9
local local4 = false
local local5 = false
if SearchPartyMember(2) == true then
  if GetChrType(1) == 2 then
    local2 = 1
  else
    local2 = 2
  end
  if GetGameProgress() >= 501 and GetJobLevel(local2) >= 30 then
    if GetQuestID() == -1 and CheckGameFlag(1435) == false then
      RegistFieldStartScript("/script/sub02/sub_0069e.lbn")
      local4 = true
      local3 = 13
    elseif CheckGameFlag(1437) == false and CheckGameFlag(1439) == true then
      RegistFieldStartScript("/script/sub02/sub_0069c.lbn")
      local5 = true
      local3 = 13
    end
  end
end
if GetGameProgress() >= 501 and local5 == false and (local4 == true or CheckGameFlag(1435) == true and CheckGameFlag(1437) == false) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 29,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0069d.lbn",
    X = 0.968506,
    Y = 0.00781,
    Z = -0.842529,
    Rot = 0
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 28,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0081a.lbn",
  X = -0.27832,
  Y = 0.00781,
  Z = -0.419189,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 83,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0070a.lbn",
  X = -0.660889,
  Y = 0.007812,
  Z = -0.053467,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 80,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0040a.lbn",
  X = 1.123779,
  Y = 0.00781,
  Z = -0.099609,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(local3)
