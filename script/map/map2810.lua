local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 10
MapInfo.Camera.Z0 = 8.700000000000001
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 20
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 13,
  Y0 = -2,
  Z0 = 8.8,
  X1 = 18,
  Y1 = 4,
  Z1 = 8.6,
  Action = 0,
  MapType = 28,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 14.936,
  Y = 0.1377,
  Z = 15.9119,
  Radius = 0.2,
  Action = 1,
  MapType = 29,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -16.3,
  Y = 0.0078,
  Z = -16.3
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(153) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2810.lbn",
    X = 12.85,
    Y = 0.0078,
    Z = 15.783
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 15.8325,
  Y = 0.0078,
  Z = 10.9524
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 13.9526,
  Y = 0.0078,
  Z = 13.8662
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
if GetGameProgress() == 501 then
  RegistFieldStartScript("/script/event/evt_0515.lbn")
elseif CheckGameFlag(830) == true and CheckGameFlag(827) == false then
  RegistFieldStartScript("/script/sub01/sub_0044j.lbn")
end
SetFieldBgmNo(4)
