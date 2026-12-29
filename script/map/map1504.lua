local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.2
MapInfo.Camera.Z0 = -4.3
MapInfo.Camera.X1 = 4.2
MapInfo.Camera.Z1 = 4.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = 0,
  Z0 = -4.2,
  X1 = 4,
  Y1 = 2,
  Z1 = -4.4,
  Action = 0,
  MapType = 15,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = 0,
  Z0 = 4.2,
  X1 = 4,
  Y1 = 2,
  Z1 = 4.4,
  Action = 0,
  MapType = 15,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 3.7114,
  Y = 1.5244,
  Z = 0.25,
  Radius = 0.3,
  Action = 1,
  MapType = 14,
  MapNo = 4,
  PosNo = 3
}
if CheckGameFlag(459) == true and CheckGameFlag(462) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0.4282,
    Y = 1.509,
    Z = -1.191,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub00/sub_0025g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 459,
    DisableFlag = 462
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -2.9934,
  Y = 1.5261,
  Z = 0.2
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(196) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1504.lbn",
    X = 0.4407,
    Y = 1.5098,
    Z = -2.801
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.0491,
  Y = 1.0076,
  Z = 2.2861
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 10
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
