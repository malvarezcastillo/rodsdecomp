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
  ID = 16,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_thf.lbn",
  X = 0.25,
  Y = 0.0078,
  Z = -1.05,
  Rot = 1
}
if CheckGameFlag(1339) == true and CheckGameFlag(694) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 7,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0098a.lbn",
    X = 0.6304,
    Y = 0.0078,
    Z = -0.7991
  }
end
MapInfo.FixNpcInfoNum = local1
local local3 = false
local local4 = false
if SearchPartyMember(3) == true then
  if GetChrType(1) == 3 then
    local2 = 1
  else
    local2 = 2
  end
  if GetGameProgress() >= 501 and GetJobLevel(local2) >= 30 then
    if GetQuestID() == -1 and CheckGameFlag(1427) == false then
      RegistFieldStartScript("/script/sub02/sub_0068e.lbn")
      local3 = true
    else
      if CheckGameFlag(1429) == false and CheckGameFlag(1432) == true then
        RegistFieldStartScript("/script/sub02/sub_0068c.lbn")
        local4 = true
      else
      end
    end
  end
end
if GetGameProgress() >= 501 and local4 == false and (local3 == true or CheckGameFlag(1427) == true and CheckGameFlag(1429) == false) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 88,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0068d.lbn",
    X = -0.804932,
    Y = 0.007812,
    Z = 0.937744,
    Rot = 2
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 10,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0083a.lbn",
  X = -1.127441,
  Y = 0.007812,
  Z = 0.559326,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 84,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0072a.lbn",
  X = -0.746338,
  Y = 0.007812,
  Z = 0.19458,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 83,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0042a.lbn",
  X = -0.468262,
  Y = 0.007812,
  Z = -0.186035,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(9)
