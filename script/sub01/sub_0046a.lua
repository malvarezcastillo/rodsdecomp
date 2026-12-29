local local1 = {}
local1.ITEM_TYPE = 0
local1.INDEX = 13
local1.NUM = 3
if CheckGameFlag(854) == true and CheckGameFlag(857) == false and CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
  OffGameFlag(85)
  AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
  ChangeScript("/script/sub01/sub_0046p.lbn")
  return
elseif CheckGameFlag(854) == true then
  ChangeScript("/script/sub01/sub_0046b.lbn")
  return
elseif CheckGameFlag(852) == true then
  ChangeScript("/script/sub01/sub_0046d.lbn")
  return
elseif CheckGameFlag(852) == false then
  ChangeScript("/script/sub01/sub_0046e.lbn")
  return
end
