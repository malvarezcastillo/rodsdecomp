local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 8.9
MapInfo.Camera.Z0 = 1.7
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 18
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.8,
  Y0 = -2,
  Z0 = 10,
  X1 = 8.6,
  Y1 = 2,
  Z1 = 18,
  Action = 0,
  MapType = 29,
  MapNo = 9,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.8,
  Y0 = -2,
  Z0 = 2,
  X1 = 8.6,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 29,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10,
  Y0 = -2,
  Z0 = 1.8,
  X1 = 20,
  Y1 = 2,
  Z1 = 1.6,
  Action = 0,
  MapType = 29,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 15,
  Y = 0,
  Z = 11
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
if CheckGameFlag(1431) == true and CheckGameFlag(1432) == false and SearchPartyMember(3) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 75,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0068h.lbn",
    X = 16.8,
    Y = 0.0078,
    Z = 6.5
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 11.741,
  Y = 0.0078,
  Z = 5.0027
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.8767,
  Y = 0.0078,
  Z = 6.5066
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 14.8987,
  Y = 0.0078,
  Z = 10.1433
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 13.1128,
  Y = 0.0078,
  Z = 12.0232
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.387,
  Y = 0.0078,
  Z = 13.3391
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 13}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 14}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(4)
