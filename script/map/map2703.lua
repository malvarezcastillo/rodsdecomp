local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4.95
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 11.8
MapInfo.Camera.Z1 = -0.95
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.9,
  Y0 = -2,
  Z0 = -5.3,
  X1 = 4.7,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 27,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.9,
  Y0 = -2,
  Z0 = -10,
  X1 = 4.7,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 27,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = -0.9,
  X1 = 6,
  Y1 = 2,
  Z1 = -0.7,
  Action = 0,
  MapType = 27,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 11.8,
  Y = 0.5078,
  Z = -11.5,
  Radius = 0.2,
  Action = 1,
  MapType = 26,
  MapNo = 12,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11.8,
  Y = 0.0078,
  Z = 11.05
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(132) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2703.lbn",
    X = 6.5483,
    Y = 0.5078,
    Z = -5.469
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.1,
  Y = 0.5078,
  Z = -10.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.3,
  Y = 0.5078,
  Z = -8.6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.3,
  Y = 0.5078,
  Z = -6.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.3,
  Y = 0.5078,
  Z = -3.3
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 6
if GetGameProgress() == 303 and CheckGameFlag(55) == false then
  RegistFieldStartScript("/script/event/evt_0315.lbn")
end
SetFieldBgmNo(8)
